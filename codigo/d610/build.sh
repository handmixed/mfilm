#!/bin/sh -e
# Builds MFILM.BIN, MFUI2.BIN and MFUI3.BIN into out/, or with "./build.sh en" the English ones into out-en/. Needs fr30-elf-gcc in PATH: see README.md here.
export SOURCE_DATE_EPOCH=1798502400      # the date About shows, 2026-12-29: the same source gives the same files
cd "$(dirname "$0")"; O=out; X=""; [ "$1" != en ] || { O=out-en; X=-DMF_ENGLISH; }; mkdir -p $O; FILMOS=../ml-dev/filmos
SRC="fos_gfx fos_film fos_ui fos_shelf fos_spr fos_pages fos_hud fos_print fos_dark fos_dev fos_lab fos_looks fos_jpeg fos_lang"
V=$(tr -d ' \r\n' < ../VERSION)
F="-O2 -std=gnu99 -Wall -ffunction-sections -fdata-sections -DFOS_KEYS_NIKON -DFOS_DT_MAX=400 -DMFILM_VERSION=\"$V\" -I$FILMOS"
OBJ=""
for s in $SRC; do
    f="$F"; [ $s = fos_lab ] && f="$F -Os"      # this gcc stops on fos_lab at plain -O2
    fr30-elf-gcc $f -c $FILMOS/$s.c -o $O/$s.o; OBJ="$OBJ $O/$s.o"
done
fr30-elf-gcc $F $X -c port_d610.c -o $O/port.o
fr30-elf-gcc -Os -std=gnu99 -Wall -c first5.c -o $O/first.o
fr30-elf-as start5.s -o $O/start.o; fr30-elf-as first5.s -o $O/firsts.o
fr30-elf-gcc -nostdlib -T first5.ld $O/firsts.o $O/first.o -lgcc -o $O/first.elf
fr30-elf-objcopy -O binary $O/first.elf $O/raw1; python3 seal.py $O/raw1 $O/MFILM.BIN
for v in 2 3; do
    fr30-elf-gcc -nostartfiles -Wl,--gc-sections -T ui$v.ld $O/start.o $O/port.o $OBJ -lm -lc -lgcc -o $O/ui$v.elf
    fr30-elf-objcopy -O binary $O/ui$v.elf $O/raw$v; truncate -s %4 $O/raw$v; python3 seal.py $O/raw$v $O/MFUI$v.BIN
done
