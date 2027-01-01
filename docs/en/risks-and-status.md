# M-Film for the Nikon D610: risks and status

*Date: 1 January 2027 · Author: handmixed*

M-Film is tested and works on one Nikon D610 with firmware C 1.04, the camera it was developed on. It has not been tried on any other.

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

| What | On a D610 | In the simulator |
| --- | --- | --- |
| Installing the modified firmware | Yes, on one camera | The installer's checks, yes. Erasing and writing, no |
| Going back from it to the official firmware | **No** | Only the installer's checks |
| Shelf and buttons | Yes | Yes |
| Moving sideways along the top menu | Yes | Yes |
| XMP files for photos already taken | Yes | Yes |
| XMP files prepared before shooting | Yes | Yes |
| 36-photo rolls | Yes | Yes |
| Screens in English | **No** | Yes |
| Opening the XMP in Camera Raw | Yes, with Portra 400 and Portra 800 | Not applicable |
| The other films in Camera Raw | **No** | The file was checked, not the program |

## If something goes wrong

- **The camera freezes while using M-Film:** turn it off. If it does not respond, take the battery out. Delete `MFILM.BIN` from the card on a computer: without that file, M-Film does not start.
- **An earlier test version froze the camera while taking a photo, and that photo was lost.** That version kept running while you were shooting. This one does not, which is why you have to turn the camera off and on before taking photos.
- **You want Nikon's firmware back:** from reading the firmware, the installer should accept the official 1.04 over the modified one, but nobody has tried it yet.
