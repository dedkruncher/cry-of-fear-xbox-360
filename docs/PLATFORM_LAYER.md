# Platform layer contract

This document defines the first portable boundary between the game/engine code
and the Xbox 360 runtime. It intentionally does not claim that libXenon has
already supplied working filesystem, audio, threading, or GPU backends.

## Design rules

- Keep game code independent of libXenon headers.
- Keep platform-specific code behind narrow C interfaces.
- Do not emulate Win32 semantics unless the engine call sites require them.
- Use explicit result codes; never silently truncate paths or buffers.
- Keep filesystem paths relative to a configured game-data root.
- Reject parent-directory traversal before joining a path to the data root.
- Add a small host-side unit test for every pure helper.
- Implement I/O, audio, threads, and rendering only after confirming the exact
  libXenon API and testing it on the target hardware.

## First implemented helper: relative path normalization

Header: `src/platform/xbox360/include/cf_platform_path.h`  
Implementation: `src/platform/xbox360/common/path.c`

The normalizer converts Windows separators to '/', collapses repeated
separators and '.' components, and rejects absolute paths, drive-qualified
paths, and '..' components. It performs lexical validation only; it does not
open files and is not a substitute for checking the final filesystem root.

Host tests: `tests/path_normalize_test.c`

## Planned interfaces (not implemented yet)

1. File operations: open/read/seek/close/stat, with explicit read-only and
   writable game-data roots.
2. Time: monotonic milliseconds and sleep/yield.
3. Input: normalized controller state and edge-triggered button events.
4. Audio: device initialization, buffer submission, and shutdown.
5. Diagnostics: logging, assertion reporting, and crash context.
6. Threads: only if the chosen runtime supports the required scheduling and
   synchronization semantics.
7. Graphics: Xenos resource creation, texture upload, command submission, and
   presentation; this requires a renderer feasibility prototype.

## Status

Only path normalization is implemented in this layer. No engine subsystem has
been connected to it. No physical Xbox 360 validation has been performed.
