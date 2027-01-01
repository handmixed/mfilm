# M-Film for the Nikon D610: development

*Date: 1 January 2027 · Author: handmixed*

## How it works

1. `stub.c` (248 bytes) is the only thing installed in the camera. It replaces the file close at the end of *Save settings* (the call at 0x3CC868) and sits in an empty area, 0xA60000. It closes that file and runs `MFILM.BIN` if it is complete and its checksum is right.
2. `first5.c` (`MFILM.BIN`) checks that the camera is idle, looks for memory still unused since power-on, and loads the interface there: `MFUI2.BIN` at 0x90100000 or `MFUI3.BIN` at 0xD0100000. They are the same program, and it picks the faster area.
3. `port_d610.c` connects M-Film to the D610's screen, buttons and card.
4. `sidecar.h` creates the XMP files. It copies the film's one from `MFXMP.BIN` for the NEFs without one and for the next 36 numbers.

Nothing of M-Film is running while you shoot.

## What was learned about firmware C 1.04

- Fujitsu FR80 processor, big-endian, running REALOS. The file functions are in `fw_d610_104.h`.
- Addresses 0x9… and 0xD… are two different memories, not two views of one.
- Screen: the menu draws at 0xDF8B0580, 640 x 480, YCbCr 4:2:2 in three planes. It is shown with 0x1C3EE4, 0x178E40 and 0x1C4554.
- Buttons: 0x116CFE reads the menu's queue. The state sent by the other processor is at 0x9E453538.
- The menu stops receiving buttons if the program never yields. That is why M-Film lowers its priority while it runs.
- The photo count only looks at JPG, NEF, TIF, NDF, AVI and MOV, so an XMP with a future number does not change the numbering.
- Nikon reserves the card before using it (0x15B9F6) and returns it afterwards (0x15BAC0). A resident program that did not do so froze the camera while shooting. That is the probable cause, not a proven one.

## Building

You need binutils 2.42, GCC 13.5 and newlib 4.4.0 for `fr30-elf`.

- **Apply `gcc-fr30-addsi.patch` first.** Without it the compiler can add a constant wrongly, and the program writes to the wrong address.
- Configure GCC with `--target=fr30-elf --enable-languages=c --with-newlib --without-headers --enable-obsolete --disable-shared --disable-threads --disable-libssp`, and newlib with `--disable-libgloss --disable-newlib-supplied-syscalls`.
- Then `code/d610/build.sh en` creates `MFILM.BIN`, `MFUI2.BIN` and `MFUI3.BIN` in `code/d610/out-en/`, and `code/d610/build.sh` the Spanish ones in `code/d610/out/`. With those versions they come out identical to the ones in `card-english/` and `card-spanish/`. The D610's own texts are in `port_d610.c` and `sidecar.h`, in both languages. The short notes the program writes to its log on the card are still in Spanish: they are part of the card files tested on the camera, and translating them would change those files.

The other card files (Python 3 with NumPy, and a C compiler for the computer):

```
cd code/ml-dev && python3 films/getluts.py          # downloads the colour tables
cd filmos/sim && make out/FOSFONT.BIN out/tables/TABLES.txt
cd ../../d610 && mkdir -p out/xmp && python3 getcurve.py
python3 genxmp.py ../ml-dev/filmos out/xmp && python3 mkpack.py ../ml-dev/filmos out/xmp out/MFXMP.BIN
S=../ml-dev/filmos; python3 be.py $S/sim/out/FOSFONT.BIN $S/sim/out/FOSFILMS.BIN $S/lang/pack/ES.BIN out 6
```

`FOSCANS.BIN` is used as it is, from `code/ml-dev/filmos/cans`. `ES.BIN` is only for the Spanish screens.

## To do

- Try M-Film on more cameras.
- Go back to the official firmware from the modified one.
- Calibrate the films' exposure for the D610.
