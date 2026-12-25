# Porting plan

## Scope

The target is a native Xbox 360 port, not a wrapper around the Windows executable. The work is split into independently testable layers so that unknowns are resolved early.

## Phase 0 — source and toolchain audit

- Record the exact upstream engine/source revision and its license.
- Identify which Cry of Fear code is original, reconstructed, or third-party.
- Inventory platform assumptions: Win32 APIs, x86 assembly, DirectX calls, DLL loading, filesystem paths, threading, audio, and input.
- Confirm a legally obtained Xbox 360 compiler/linker/runtime and the supported C/C++ language level.
- Confirm the expected XEX entry point, subsystem settings, and deployment/debug workflow.

**Exit criteria:** a reproducible toolchain note and a dependency map. No game assets are copied into this repository.

## Phase 1 — minimal console executable

- Create the smallest possible native executable for the confirmed toolchain.
- Initialize the video/output path and draw a simple diagnostic screen.
- Poll one controller and display button state.
- Log startup and shutdown diagnostics using a verified console-supported mechanism.

**Exit criteria:** the XEX launches from Aurora on the target RGH3 console, renders reliably, reads controller input, and exits/restarts without a crash.

## Phase 2 — platform abstraction

Implement and test narrow services for:

- file access and path normalization;
- monotonic time and sleep;
- memory allocation and diagnostics;
- threads, synchronization, and atomics;
- controller input;
- audio output;
- logging and crash diagnostics.

Do not assume Win32 behavior maps directly to Xbox 360 behavior.

## Phase 3 — renderer

- Audit the engine renderer and its required graphics API features.
- Select a backend only after confirming the Xbox 360 SDK/runtime interfaces.
- Port resource creation, texture formats, vertex/index buffers, shaders or fixed-function equivalents, render state, and presentation.
- Establish performance and memory budgets on hardware.

## Phase 4 — engine and game integration

- Port engine modules and game logic in dependency order.
- Replace unsupported dynamic-library loading and incompatible binary modules.
- Verify resource formats and game-specific engine extensions.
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

## Phase 6 — release packaging

- Produce a verified XEX.
- Package it in a format Aurora can launch (for example, a GOD package if the build and packaging tools support it).
- Test internal-HDD installation, title metadata, controller behavior, save paths, and recovery after a crash.
- Publish only code and metadata that may legally be redistributed. Game data remains user-supplied.

## Current blockers

- Developer PC operating system and hardware are not yet known.
- Xbox 360 toolchain and SDK availability are not yet confirmed.
- No upstream source tree has been imported or audited.
- No console executable has been built or tested.

These are blockers, not completed tasks.
