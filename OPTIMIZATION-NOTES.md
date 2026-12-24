Experimental kernel-only build based on upstream v0.12.0 (84de598348e94b9dc246fa59b4b42888b4da8d51).

Pass 03 retains the earlier FramePace optimization and adds a 256-entry advisory IOSurface lookup cache under the existing shared lock. Each hit verifies the live ID and retirement state; misses fall back to the original scan. Cache disabled on ID wrap. FramePhase caches tail/spread for unchanged sample windows; the control loop still updates on schedule.

Host frame pacing suite passed. Host IOSurface suite reported all 208 checks OK, including new collision and stale-entry checks; a temporary x86-only trap header adaptation was required for compiling that test and is NOT included in this package. No Android build or FPS measurements performed for this revision.

Workflow retains the successful Linux-only approach (absolute SDK manager detection, NDK 29, same official base APK hash). Other APK entries retained by repack script. Experimental signing key is newly generated per build; Android may reject updates to a previous experimental APK unless signed with the same key. Back up data before changing installation. No GPU host, shaders, artwork, resolution, or effects modified.
