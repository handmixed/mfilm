# M-Film para la Nikon D610: desarrollo

*Fecha: 1 de enero de 2027 · Autor: handmixed*

## Cómo funciona

1. `stub.c` (248 bytes) es lo único que se instala en la cámara. Sustituye al cierre del archivo al final de *Guardar ajustes* (llamada en 0x3CC868) y está en una zona vacía, 0xA60000. Cierra ese archivo y ejecuta `MFILM.BIN` si está completo y su suma es correcta.
2. `first5.c` (`MFILM.BIN`) comprueba que la cámara está en reposo, busca memoria que siga sin usar desde el encendido y carga ahí la interfaz: `MFUI2.BIN` en 0x90100000 o `MFUI3.BIN` en 0xD0100000. Son el mismo programa, y elige la zona más rápida.
3. `port_d610.c` conecta M-Film con la pantalla, los botones y la tarjeta de la D610.
4. `sidecar.h` crea los XMP. Copia el del carrete desde `MFXMP.BIN` para los NEF que no lo tienen y para los 36 números siguientes.

Al disparar no queda nada de M-Film en marcha.

## Lo aprendido del firmware C 1.04

- Procesador Fujitsu FR80, big-endian, con el sistema REALOS. Las funciones de archivos están en `fw_d610_104.h`.
- Las direcciones 0x9… y 0xD… son dos memorias distintas, no dos vistas de la misma.
- Pantalla: el menú dibuja en 0xDF8B0580, 640 x 480, YCbCr 4:2:2 en tres planos. Se muestra con 0x1C3EE4, 0x178E40 y 0x1C4554.
- Botones: 0x116CFE lee la cola del menú. El estado que llega del otro procesador está en 0x9E453538.
- El menú deja de recibir botones si el programa no cede tiempo. Por eso M-Film baja su prioridad mientras funciona.
- El recuento de fotos solo mira JPG, NEF, TIF, NDF, AVI y MOV, así que un XMP con un número futuro no altera la numeración.
- Nikon reserva la tarjeta antes de usarla (0x15B9F6) y la devuelve después (0x15BAC0). Un programa residente que no lo hacía congeló la cámara al disparar. Es la causa probable, sin demostrar.

## Compilar

Hacen falta binutils 2.42, GCC 13.5 y newlib 4.4.0 para `fr30-elf`.

- **Aplica antes `gcc-fr30-addsi.patch`.** Sin él, el compilador puede sumar mal una constante, y el programa escribe en una dirección equivocada.
- Configura GCC con `--target=fr30-elf --enable-languages=c --with-newlib --without-headers --enable-obsolete --disable-shared --disable-threads --disable-libssp`, y newlib con `--disable-libgloss --disable-newlib-supplied-syscalls`.
- Después, `codigo/d610/build.sh` crea `MFILM.BIN`, `MFUI2.BIN` y `MFUI3.BIN` en `codigo/d610/out/`, y `codigo/d610/build.sh en` los de la pantalla en inglés en `codigo/d610/out-en/`. Con esas versiones salen idénticos a los de `card-spanish/` y `card-english/`. Los textos propios de la D610 están en `port_d610.c` y `sidecar.h`, en los dos idiomas.

Los demás archivos de la tarjeta (Python 3 con NumPy, y un compilador de C para el ordenador):

```
cd codigo/ml-dev && python3 films/getluts.py          # descarga las tablas de color
cd filmos/sim && make out/FOSFONT.BIN out/tables/TABLES.txt
cd ../../../d610 && mkdir -p out/xmp && python3 getcurve.py
python3 genxmp.py ../ml-dev/filmos out/xmp && python3 mkpack.py ../ml-dev/filmos out/xmp out/MFXMP.BIN
S=../ml-dev/filmos; python3 be.py $S/sim/out/FOSFONT.BIN $S/sim/out/FOSFILMS.BIN $S/lang/pack/ES.BIN out 6
```

`FOSCANS.BIN` se usa tal cual, desde `codigo/ml-dev/filmos/cans`.

## Pendiente

- Probar M-Film en más cámaras, y la pantalla en inglés en una.
- Probar la vuelta al firmware oficial.
- Calibrar la exposición de las películas para la D610.
