# Xbox 360 platform layer

The first hardware probe lives in `src/bringup/` and uses the public libXenon API. This directory is reserved for reusable platform services once their APIs and runtime assumptions are verified.

## Current execution model

- libXenon targets bare-metal Xbox 360 homebrew and emits a PowerPC ELF for XeLL Reloaded.
- This is not a Microsoft XEX.
- Aurora launch integration is a separate requirement and must be tested rather than assumed.
- A later XEX target may require a different legitimate development toolchain/runtime.

## Platform services to implement

- file access and path normalization;
- monotonic time and sleep;
- memory allocation and diagnostics;
- threads, synchronization, and atomics;
- controller input;
- audio output;
- logging and crash diagnostics;
- Xenos GPU resource and presentation abstractions.

Before implementing a service, record the exact headers, APIs, ABI assumptions, and hardware test used. Avoid guessed function names and unverified SDK interfaces.

The first milestone is a small working platform layer, not a direct compile of the entire Windows game.