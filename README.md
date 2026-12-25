# Cry of Fear — Xbox 360 Port

Experimental native-port project targeting Xbox 360 consoles running RGH/JTAG and the Aurora dashboard.

**Status: research and bring-up only. No playable build exists yet.**

## Goals

- Investigate a legally obtained Cry of Fear installation and available engine source.
- Establish a native Xbox 360 executable (XEX) bring-up path.
- Port engine/platform services before attempting full game compatibility.
- Preserve the original game's content and behavior where technically and legally possible.
- Package a verified build for launching through Aurora only after the executable works.

## Target

- Console: Xbox 360 Slim
- Homebrew environment: RGH3
- Dashboard: Aurora
- Storage: internal HDD
- Initial milestone: a minimal XEX that starts, initializes the console video/input path, and exits cleanly.

## Important technical constraints

Xbox 360 uses a PowerPC-based Xenon CPU and a console-specific graphics/runtime environment. A Windows x86 executable or Windows game DLL cannot be copied to the console and expected to run. The port needs a compatible compiler/toolchain, platform layer, graphics backend, audio/input/file-system integration, and replacements or ports for incompatible game modules.

The Xbox 360 XDK and some related SDK components are proprietary. This repository does not include them. Build instructions must use a legitimately obtained development environment. Do not commit SDK binaries, game assets, copyrighted game data, keys, or console NAND files.

## Repository layout

- `docs/` — design notes, research, milestones, and test records.
- `src/platform/xbox360/` — console-specific platform implementation (to be added after toolchain/API verification).
- `tests/` — portable tests for code that can be validated without an Xbox 360.

## Development principles

1. Keep the original game data out of Git.
2. Keep platform-independent engine code separate from Xbox 360-specific code.
3. Record the exact compiler, SDK, target ABI, and build command before claiming a successful build.
4. Test each milestone on hardware; Aurora visibility alone does not prove that a title is playable.
5. Do not claim compatibility until it has been verified on a real console.

## Current next step

Identify the available source tree and licenses for the engine/game code, then confirm the Xbox 360 development toolchain available to the developer.