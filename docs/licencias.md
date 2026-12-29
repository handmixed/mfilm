# M-Film para la Nikon D610: licencias y créditos

*Fecha: 29 de diciembre de 2026 · Autor: handmixed*

Este proyecto existe gracias a **[M-Film](https://github.com/HNGSeries/mfilm-canon-film-simulation), de HNGSeries**. La interfaz, los carretes y sus colores son suyos. Esta adaptación a Nikon es independiente: HNGSeries no la ha hecho ni la mantiene, así que no le pidas ayuda con ella.

| Parte | Autor | Licencia |
| --- | --- | --- |
| M-Film (`codigo/ml-dev`) y esta adaptación (`codigo/d610`, `instalador`) | HNGSeries; cambios para Nikon: handmixed | [GPL-2.0](../LICENSE) |
| Tablas de color de 53 películas, dentro de `tarjeta/MFXMP.BIN` | [Pat David](https://patdavid.net) | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) |
| Tablas de color de 20 películas, dentro de `tarjeta/MFXMP.BIN` y en `codigo/ml-dev/films/spektra` | Derivadas de [spektrafilm](https://github.com/andreavolpato/spektrafilm), de Andrea Volpato | [CC BY-SA 4.0](../codigo/ml-dev/films/spektra/SPEKTRAFILM_LICENSE.txt) |
| Etiquetas de los carretes (`tarjeta/FOSCANS.BIN`) | HNGSeries | GPL-2.0 |
| Letra Barlow (`tarjeta/FOSFONT.BIN`, `tarjeta/ES.BIN`) | The Barlow Project Authors | [SIL OFL 1.1](../codigo/ml-dev/filmos/fonts/OFL.txt) |
| Bibliotecas del compilador incluidas en los programas (newlib, libgcc) | Sus autores | Licencias libres de tipo BSD, y GPL con excepción de biblioteca |

Los detalles de las partes de M-Film están en su [THIRD_PARTY.md](../codigo/THIRD_PARTY.md).

## Qué se ha cambiado

- **En las tablas:** se han pasado a tablas de 32 puntos por lado en sRGB para Camera Raw, y se les ha quitado la curva que Camera Raw añade. `tarjeta/MFXMP.BIN` se comparte entero bajo CC BY-SA 4.0. El autor de spektrafilm pide que sus tablas no se vendan sueltas como colección.
- **En el código de M-Film,** en diciembre de 2026 y a partir de su commit `8a71d092`: lectura de los NEF de la D610 (`fos_nef.h`, `fos_dev.c`), mismos resultados en un procesador big-endian (`fos_dev.c`), y botones y menú de la D610 (`fos_ui.c`, `fos_shelf.c`).
- **No se incluyen** sus fotos de muestra, su web ni la parte de Magic Lantern. Están en el proyecto original.

## Marcas

Nikon y D610 son marcas de Nikon Corporation. Los nombres de las películas son de sus dueños y solo indican qué película se imita. Este proyecto no tiene relación con Nikon, Kodak, Fujifilm, Ilford, CineStill, Adobe ni ningún otro fabricante.

El firmware de Nikon **no se incluye**, ni entero ni en parte. El instalador solo lleva los bytes que cambian.
