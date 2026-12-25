# Porting plan

## Scope

The target is a native Xbox 360 port, not a wrapper around the Windows executable. Work is split into independently testable layers.

## Phase 0 — source, license, and toolchain audit

- Record upstream source revisions and component licenses.
- Separate permissively licensed tools/additions from reconstructed Cry of Fear code whose rights remain with its original authors.
- Inventory platform assumptions: Win32 APIs, x86 assembly, OpenGL calls, DLL loading, filesystem paths, threading, audio, and input.
- Establish the public libXenon/XeLL route for the first homebrew test.
- Research a legitimate Aurora-launchable XEX route separately; do not assume ELF is XEX-compatible.

**Exit criteria:** documented source provenance, build environment, executable format, and launch workflow.

## Phase 1 — minimal console executable

- Build the diagnostic program in `src/bringup/` using the Free60 libXenon container.
- Produce a PowerPC `.elf32` artifact.
- Test it on the target RGH3 console through XeLL Reloaded.
- Verify video output, USB controller polling, and clean exit.
- Investigate an Aurora-accessible launch method for this ELF. The documented direct libXenon route is XeLL; Aurora/GOD support is not assumed.

**Exit criteria:** CI build passes and the owner confirms the ELF boots on hardware. This does not yet satisfy the final Aurora game-launch requirement.

## Phase 2 — platform abstraction

Implement and test narrow services for:

- file access and path normalization;
- monotonic time and sleep;
- memory allocation and diagnostics;
- threads, synchronization, and atomics;
- controller input;
- audio output;
- logging and crash diagnostics.

Do not assume Win32 behavior maps directly to libXenon or to an XDK runtime.

## Phase 3 — renderer feasibility

Cry of Fear's custom GoldSrc build uses a Paranoia OpenGL renderer. The target Xenos GPU interfaces are not desktop OpenGL or Direct3D 9. This is a substantial renderer port, not a simple API switch.

- Audit all engine and client rendering paths.
- Identify the OpenGL feature set and fixed-function/immediate-mode dependencies.
- Prototype a minimal Xenos renderer and texture upload path.
- Establish resource, memory, and performance budgets on hardware.
- Compare rendered output against a legally obtained PC reference build.

## Phase 4 — engine and game integration

- Resolve source provenance and redistribution permissions before importing code.
- Port engine modules in dependency order.
- Replace unsupported dynamic-library loading and incompatible binary modules.
- Verify resource formats and Cry of Fear-specific engine extensions.
- Load a small test map before attempting the full campaign.

## Phase 5 — gameplay completeness

Test, in order:

1. title/menu flow;
2. player movement and camera;
3. weapon switching and firing;
4. enemies and damage;
5. scripted events and triggers;
6. save/load and checkpoints;
7. audio, subtitles, and cinematics;
8. all campaign maps and endings.

## Phase 6 — Aurora release packaging

- Establish and verify the final Aurora launch mechanism.
- Produce a real XEX only with a compatible, legitimate toolchain and verified loader requirements.
- Produce GOD packaging only if appropriate for the final executable and launch method; packaging does not convert ELF to XEX.
- Test internal-HDD installation, title metadata, controller behavior, save paths, and recovery after a crash.
- Publish only code and metadata that may legally be redistributed. Game data remains user-supplied.

## Current blockers

- The diagnostic ELF builds successfully in CI, including ELF32/big-endian/PowerPC checks.
- No physical-console boot test has been performed.
- No Aurora-compatible final launch route has been verified.
- No playable engine/game port exists.
- Reconstructed Cry of Fear code has mixed provenance and cannot be presumed redistributable.

These are blockers, not completed tasks.