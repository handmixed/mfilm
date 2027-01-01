# M-Film para la Nikon D610: instalación

*Fecha: 1 de enero de 2027 · Autor: handmixed*

M-Film te deja elegir un carrete en la pantalla de la cámara y guarda junto a cada NEF un archivo XMP, para que Camera Raw lo abra ya con el color de esa película.

![La estantería de carretes en la pantalla de la D610](../images/shelf-spanish.png)

Estos pasos están probados en una Nikon D610 real. Lee primero [Riesgos y estado](risks-and-status.md). Necesitas una D610 con el firmware **C 1.04** (Configuración > Versión del firmware), una batería cargada al máximo y una tarjeta SD de la que ya tengas copia.

El resto del proyecto está [en inglés](../../README.md).

Descarga este proyecto con el botón **Code > Download ZIP** y descomprímelo.

## 1. Conseguir el firmware oficial

Descárgalo de la [página de Nikon para la D610](https://downloadcenter.nikonimglib.com/en/download/fw/317.html) y ábrelo. Dentro está `D610_0104.bin`. Guárdalo: también es el que necesitarías para volver atrás.

## 2. Instalar primero el oficial

Es un ensayo: comprueba que tu cámara, tu tarjeta y tu batería completan una instalación con el archivo de Nikon. También tiene riesgo si se corta.

1. Formatea la tarjeta en la cámara. Esto borra todas sus fotos.
2. Copia `D610_0104.bin` a la tarjeta, fuera de cualquier carpeta, y ponla en la ranura 1.
3. En la cámara: Configuración > Versión del firmware > Actualizar. No toques nada ni la apagues hasta que diga que ha terminado.
4. Apaga, saca la tarjeta, enciende y haz una foto.

Si no aparece la opción de actualizar, o algo falla, **no sigas**.

## 3. Crear el firmware modificado

Abre `installer/create-firmware-spanish.html` en el navegador y elige `D610_0104.bin`. Si es exactamente el oficial, podrás guardar `D610_MF1.bin`. El archivo no sale de tu ordenador.

Si prefieres la terminal: `python3 installer/create_firmware.py D610_0104.bin`

El resultado siempre tiene esta suma SHA-256: `d178526c06d4693912630249de1a3a54feb2cffd5a61d63c4ac0daa45e78979c`

## 4. Instalar el modificado

1. Formatea la tarjeta otra vez y copia solo `D610_MF1.bin`, fuera de cualquier carpeta.
2. Instálalo como en el paso 2. La cámara mostrará C 1.04 como versión actual y como nueva: es normal.
3. Apaga, saca la tarjeta, enciende, haz una foto y revisa los menús. La cámara debe comportarse como siempre.

## 5. Preparar la tarjeta

1. Formatea la tarjeta en la cámara y haz al menos una foto. M-Film necesita una para saber el número de la siguiente.
2. Copia los ocho archivos de `card-spanish/` (o los siete de `card-english/`, si quieres la pantalla en inglés) junto a la carpeta `DCIM`, no dentro.

Si formateas la tarjeta más adelante, repite este paso. El firmware no hay que volver a instalarlo.

Sigue en [Uso](use.md).

## Volver al firmware oficial

Formatea la tarjeta, copia solo `D610_0104.bin` y repite el paso 2. La reinstalación del 1.04 oficial está probada en la cámara. Falta confirmarla partiendo del firmware modificado, que no cambia el instalador.

## Actualizar M-Film o cambiar de idioma

Copia los archivos de `card-spanish/` o de `card-english/` encima de los anteriores.
