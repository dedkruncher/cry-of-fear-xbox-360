# Xbox 360 platform layer

This directory is reserved for the native console implementation.

No platform code is added yet because the compiler, SDK headers, runtime APIs, and target ABI have not been identified. Guessing these interfaces would create code that looks plausible but cannot be built or safely tested.

Before implementation, record:

- compiler and linker versions;
- target CPU/ABI and calling convention;
- available C/C++ standard library support;
- XEX entry-point and subsystem requirements;
- video, controller, audio, filesystem, thread, and logging APIs;
- deployment and hardware-debug procedure.

The first implementation should be a minimal diagnostic XEX, not an attempt to compile the entire game at once.
