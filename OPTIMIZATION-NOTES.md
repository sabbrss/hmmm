# Experimental optimization pass 01

Based on iDroid 0.11.0 (4dd8a9ade0fcb81839612122e55c1730877cf5cc).

- FramePace avoids recalculating its percentile when a full sample window replaces an identical value. No pacing policy or visual settings changed.
- SurfaceWrites uses sorted lookup for large overlapping download snapshots, retaining the existing short-list path and exact pair semantics. The threshold (32 entries in both lists) is a provisional engineering choice, not device-tuned.
- Added regression coverage for stable/changing timing samples and large snapshots with concurrent writes and retirement.
- Five host tests compiled and passed with g++ C++20 on Linux: framepacetest, surfacewritestest, queuewaiterstest, displaygatetest, displayeventstest.
- No Android APK built, no on-device profiling or FPS gain measured. No driver capability checks, GPU fallback, visual settings, or firmware modifications changed. RenderBox GPU is already conditional on driver capabilities (Gpu.java, gpu/README.md).

# Experimental optimization pass 02

- `gpu/host/queue_waiters.hpp`: remove a woken/timed-out waiter in O(1) rather than scanning the singly linked list under the host mutex. Notifications still scan and retain their original predicates and semantics. The additional pointer is per waiting reader; no heap allocations are added.
- `tests/host/queuewaiterstest.cpp`: regression case with 12 concurrent waiters released in mixed order, including head, middle and tail, to exercise backlink maintenance. Existing cancellation, timeout and completion tests retained.
- Six Linux host binaries compiled with g++ C++20 and passed: framepacetest, surfacewritestest, queuewaiterstest, displaygatetest, displayeventstest, swapimagestest. Queuewaiterstest passed 30 additional repetitions.
- No Android APK built or signed; no device-level performance measurement. No visual settings, GPU feature checks or guest services changed. This pass does not claim to fix App Store, IPA compatibility, or RenderBox driver limitations.
