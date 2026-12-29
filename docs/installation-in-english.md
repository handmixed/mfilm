# M-Film for the Nikon D610: installation, use and risks

*Date: 29 December 2026 · Author: handmixed*

An independent adaptation of [M-Film](https://github.com/HNGSeries/mfilm-canon-film-simulation) by HNGSeries. Pick a film roll on the camera's screen, shoot NEF, and each photo gets an XMP file beside it that Camera Raw opens with that film's colour. The NEF is never changed.

## Risks

- **You can lose the camera.** You have to install a modified firmware. If the update is interrupted, or the file has a fault we have not seen, the camera may not start again, and there is no known safe way to recover it.
- **Only for the Nikon D610 with firmware C 1.04.** Not for the D600 or any other camera.
- It has been tried on **one** camera. Going back from the modified firmware to Nikon's **has not been tried**. The 36-photo rolls and moving sideways along the top menu have only been tried in a simulator.
- It is unofficial. Expect to lose your warranty, and read Nikon's own terms for its download.
- With the modified firmware, *Save settings* runs whatever `MFILM.BIN` is on the card. Only use files you trust.
- There is no warranty of any kind. The decision and the risk are yours.

## Installation

You need a fully charged battery and an SD card whose photos you have already copied. Download this project with **Code > Download ZIP** and unzip it.

1. Get the official update from [Nikon's D610 page](https://downloadcenter.nikonimglib.com/en/download/fw/317.html). It contains `D610_0104.bin`. Keep that file.
2. **Install the official file first,** as a rehearsal. Format the card in the camera, copy `D610_0104.bin` to its top level, put it in slot 1, and choose Setup menu > Firmware version > Update. Do not touch the camera until it says it has finished. If there is no update option, or anything fails, stop here.
3. Open `instalador/crear-firmware.html` in your browser and choose `D610_0104.bin`. If it is exactly Nikon's file, you can save `D610_MF1.bin`. Nothing is uploaded. Or run `python3 instalador/crear_firmware.py D610_0104.bin`.
4. Format the card again, copy only `D610_MF1.bin`, and install it the same way. The camera shows C 1.04 as both the current and the new version. That is normal.
5. Turn the camera off, take the card out, turn it on, take a photo and check the menus. It should behave as before.
6. Format the card, take at least one photo, and copy the eight files in `tarjeta/` next to the `DCIM` folder, not inside it.

To go back, install `D610_0104.bin` again. It should work, but nobody has tried it yet.

## Use

The camera's screens are in Spanish for now.

1. Turn the camera off and on, then choose Setup menu > Save/load settings > **Save settings**.
2. The first time, it asks for six buttons: *arriba* (up), *abajo* (down), *izquierda* (left), *derecha* (right), OK and MENU.
3. Left and right change the roll. Up goes to the top menu, where left and right change the shelf, and down goes back. Press **OK** to load a roll, and OK again if it asks to finish the one before. Wait for "Listo para 36 fotos" (ready for 36 photos).
4. **Turn the camera off and on before you shoot.**
5. Copy each NEF together with its XMP and open it in Camera Raw.

The camera does not tell you when you reach photo 36. After that, open *Save settings* again: it offers to create the XMP files that are missing, and then you can load another roll.

If the camera freezes, turn it off, or take the battery out. Delete `MFILM.BIN` from the card on a computer, and M-Film no longer starts.

## Licences

The code is [GPL-2.0](../LICENSE). The colour tables, including `tarjeta/MFXMP.BIN`, are CC BY-SA 4.0, by Pat David and derived from spektrafilm by Andrea Volpato. Full credits are in [licencias.md](licencias.md). Not affiliated with Nikon, HNGSeries, Adobe or any film maker. Nikon's firmware is not included.
