// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>

namespace idroid {

// Host::lock_ covers both the queue state and this short list of blocked readers.
// A wait borrows no Queue storage. The queue can move or disappear during a wait.
class QueueWaiters {
  struct Wait {
    uint64_t queue, through, reader;
    std::condition_variable changed;
    Wait* next;
    Wait** prev_link;
  };
  Wait* head_ = nullptr;

 public:
  void wait_until(std::unique_lock<std::mutex>& lock, uint64_t queue, uint64_t through,
                  std::chrono::steady_clock::time_point deadline, uint64_t reader = 0) {
    Wait w{queue, through, reader, {}, head_, &head_};
    if (head_) head_->prev_link = &w.next;
    head_ = &w;
    w.changed.wait_until(lock, deadline);
    // Unlink in constant time under Host::lock_, even when newer readers
    // were inserted while this one slept.
    *w.prev_link = w.next;
    if (w.next) w.next->prev_link = w.prev_link;
  }

  // All matching readers can proceed. They recheck the entire snapshot on wake.
  unsigned completed(uint64_t queue, uint64_t through) {
    unsigned count = 0;
    for (auto* w = head_; w; w = w->next) {
      if (w->queue != queue || w->through > through) continue;
      w->changed.notify_one();
      ++count;
    }
    return count;
  }

  // A closing reader must leave before detach can remove its own queues.
  // Plain CPU surface locks have no client and never take this wake.
  unsigned cancel(uint64_t reader) {
    if (!reader) return 0;
    unsigned count = 0;
    for (auto* w = head_; w; w = w->next) {
      if (w->reader != reader) continue;
      w->changed.notify_one();
      ++count;
    }
    return count;
  }

  // A block release can remove multiple queues. Recheck on every teardown path.
  void removed() {
    for (auto* w = head_; w; w = w->next) w->changed.notify_one();
  }
};

}  // namespace idroid
