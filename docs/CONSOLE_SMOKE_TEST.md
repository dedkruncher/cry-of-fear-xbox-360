# First console smoke test

This procedure tests only the libXenon bring-up probe. It does not install a game,
modify NAND, or create an Aurora title.

## Build artifact

The successful GitHub Actions run is:
https://github.com/dedkruncher/cry-of-fear-xbox-360/actions/runs/51744852997

Artifact: `cryoffear-x360-bringup-elf32` (ZIP). Download it from the run's
Artifacts section and extract the file `cryoffear_x360_bringup.elf32`.

## Prepare USB

1. Use a USB drive formatted as FAT32.
2. Copy the extracted ELF to the root of the drive.
3. Rename the copied file to exactly `xenon.elf`.
4. Safely eject the drive.

A phone with USB-OTG and a file manager capable of extracting ZIP archives may
be sufficient; otherwise a computer or another device that can write a FAT32
USB drive is needed.

## Boot

1. Shut down the Xbox 360.
2. Insert the USB drive.
3. Start XeLL Reloaded using the console's configured XeLL boot method. On many
   RGH/JTAG consoles this is the DVD eject-button cold-boot method; console
   configurations can differ.
4. XeLL Reloaded should scan USB storage and load `xenon.elf`.
5. Expected diagnostic text: "Cry of Fear - Xbox 360 bring-up", followed by
   initialization messages. Press Guide or Y to exit the probe.

XeLL Reloaded's ELF loading behavior and USB/FAT support are documented by the
[Free60 XeLL-Reloaded project](https://github.com/Free60Project/xell-reloaded)
and the [ConsoleMods XeLL guide](https://consolemods.org/wiki/Xbox_360%3AXeLL).

## Safety and reporting

- Do not rename the ELF to `.xex`; it is not an XEX.
- Do not flash NAND or replace XeLL to run this test.
- If the screen stays black, report the XeLL version, video connection
  (HDMI/component), and whether XeLL itself can see the USB drive.
- If it boots, report whether the text appears and whether Guide/Y exits.

A successful CI build proves compilation and artifact creation only. It does
not prove the program has been tested on a physical Xbox 360.
