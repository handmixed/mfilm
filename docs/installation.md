# M-Film for the Nikon D610: installation

*Date: 1 January 2027 · Author: handmixed*

These steps have been tested on a real Nikon D610. First read [Risks and status](risks-and-status.md). You need a D610 with firmware **C 1.04** (Setup menu > Firmware version), a fully charged battery, and an SD card whose photos you have already copied.

Download this project with the **Code > Download ZIP** button and unzip it.

## 1. Get the official firmware

Download it from [Nikon's D610 page](https://downloadcenter.nikonimglib.com/en/download/fw/317.html) and open it. Inside is `D610_0104.bin`. Keep it: it is also the file you would need to go back.

## 2. Install the official one first

This is a rehearsal: it checks that your camera, card and battery can complete an installation with Nikon's own file. It also carries a risk if it is interrupted.

1. Format the card in the camera. This erases all its photos.
2. Copy `D610_0104.bin` to the card, outside any folder, and put the card in slot 1.
3. On the camera: Setup menu > Firmware version > Update. Do not touch anything or turn the camera off until it says it has finished.
4. Turn it off, take the card out, turn it on and take a photo.

If the update option does not appear, or anything fails, **stop here**.

## 3. Create the modified firmware

Open `installer/create-firmware.html` in your browser and choose `D610_0104.bin`. If it is exactly the official file, you can save `D610_MF1.bin`. The file never leaves your computer.

If you prefer the terminal: `python3 installer/create_firmware.py D610_0104.bin`

The result always has this SHA-256: `d178526c06d4693912630249de1a3a54feb2cffd5a61d63c4ac0daa45e78979c`

## 4. Install the modified one

1. Format the card again and copy only `D610_MF1.bin`, outside any folder.
2. Install it as in step 2. The camera shows C 1.04 as both the current and the new version. That is normal.
3. Turn it off, take the card out, turn it on, take a photo and check the menus. The camera should behave as always.

## 5. Prepare the card

1. Format the card in the camera and take at least one photo. M-Film needs one to know the number of the next.
2. Copy the seven files in `card-english/` next to the `DCIM` folder, not inside it.

If you format the card later, repeat this step. The firmware does not need installing again.

Continue with [Use](use.md).

## Going back to the official firmware

Format the card, copy only `D610_0104.bin` and repeat step 2. Reinstalling the official 1.04 has been tested on the camera. It has yet to be confirmed starting from the modified firmware, which does not change the installer.

## Updating M-Film or changing the language

Copy the files in `card-english/` or `card-spanish/` over the old ones.
