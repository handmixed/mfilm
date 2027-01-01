# M-Film for the Nikon D610: risks and status

*Date: 1 January 2027 · Author: handmixed*

M-Film is tested and works on one real Nikon D610 with firmware C 1.04, the camera it was developed on. It has not been tried on any other.

## Before you install anything

- **You can lose the camera.** If the installation is interrupted, or the file has a fault we have not seen, it may not start again. There is no known safe way to recover it.
- **It is only for the Nikon D610 with firmware C 1.04.** Do not install it on any other camera, including the D600.
- It is unofficial firmware. Expect to lose your warranty, and do not expect help from Nikon.
- Nikon's download has its own terms of use. Read them and decide whether you accept them.
- With the modified firmware, the camera runs whatever `MFILM.BIN` is on the card each time you choose *Save settings*. Only use files you trust.
- Copy all the photos off the card first.

Everything is offered without any warranty, as the [licence](../../LICENSE) says. The decision and the risk belong to whoever installs it.

## What changes in the firmware

253 bytes out of 12.5 MB: 248 of new code in an empty area, 3 of a call and 2 of a checksum. When *Save settings* finishes, that code looks for `MFILM.BIN` on the card. If it is not there, the camera carries on as usual. The rest of M-Film lives on the card, and leaves the camera's memory when you turn it off.

## What has been tested

Tested and working on the camera, a D610 with firmware C 1.04:

- Installing the modified firmware.
- Reinstalling Nikon's official 1.04 firmware from the card, the same file used to go back. This was done before installing the modified one.
- The shelf, the buttons and the top menu.
- Loading 36-photo rolls, with their XMP files prepared before shooting.
- Creating the XMP files for photos already taken.
- The screens in English and in Spanish.
- Opening the XMP files in Camera Raw, with Portra 400 and Portra 800.

Not tested yet:

- Going back to Nikon's official firmware from the modified one.
- Other D610 cameras.
- The other films in Camera Raw. Their files are made the same way and were checked one by one, but not all of them have been opened in the program.

## If something goes wrong

- **The camera freezes while using M-Film:** turn it off. If it does not respond, take the battery out. Delete `MFILM.BIN` from the card on a computer: without that file, M-Film does not start.
- **An earlier test version froze the camera while taking a photo, and that photo was lost.** That version kept running while you were shooting. This one does not, which is why you have to turn the camera off and on before taking photos.
- **You want Nikon's firmware back:** install the official 1.04 from the card. The camera accepts reinstalling it even when it already has 1.04, and the modified firmware does not change the installer. It has yet to be confirmed starting from the modified one.
