# M-Film for the Nikon D610: licences and credits

*Date: 1 January 2027 · Author: handmixed*

This project exists thanks to **[M-Film](https://github.com/HNGSeries/mfilm-canon-film-simulation), by HNGSeries**. The interface, the films and their colours are theirs. This Nikon adaptation is independent: HNGSeries did not make it and does not maintain it, so please do not ask them for help with it.

| Part | Author | Licence |
| --- | --- | --- |
| M-Film (`codigo/ml-dev`) and this adaptation (`codigo/d610`, `instalador`) | HNGSeries; changes for Nikon: handmixed | [GPL-2.0](../../LICENSE) |
| Colour tables of 53 films, inside `MFXMP.BIN` | [Pat David](https://patdavid.net) | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) |
| Colour tables of 20 films, inside `MFXMP.BIN` and in `codigo/ml-dev/films/spektra` | Derived from [spektrafilm](https://github.com/andreavolpato/spektrafilm), by Andrea Volpato | [CC BY-SA 4.0](../../codigo/ml-dev/films/spektra/SPEKTRAFILM_LICENSE.txt) |
| Canister labels (`FOSCANS.BIN`) | HNGSeries | GPL-2.0 |
| Barlow typeface (`FOSFONT.BIN`, `ES.BIN`) | The Barlow Project Authors | [SIL OFL 1.1](../../codigo/ml-dev/filmos/fonts/OFL.txt) |
| Compiler libraries inside the programs (newlib, libgcc) | Their authors | BSD-style free licences, and GPL with the runtime library exception |

The details of M-Film's own parts are in its [THIRD_PARTY.md](../../codigo/THIRD_PARTY.md).

## What was changed

- **In the tables:** converted to tables of 32 points a side in sRGB for Camera Raw, with the curve Camera Raw adds taken out. `MFXMP.BIN` as a whole is shared under CC BY-SA 4.0. The author of spektrafilm asks that these tables not be sold on their own as a pack.
- **In M-Film's code,** in December 2026 and starting from its commit `8a71d092`: reading the D610's NEF files (`fos_nef.h`, `fos_dev.c`), the same results on a big-endian processor (`fos_dev.c`), and the D610's buttons and menu (`fos_ui.c`, `fos_shelf.c`).
- **Not included:** its sample photos, its website and the Magic Lantern part. They are in the original project.

## Trademarks

Nikon and D610 are trademarks of Nikon Corporation. Film names belong to their owners and only say which film is imitated. This project has no connection with Nikon, Kodak, Fujifilm, Ilford, CineStill, Adobe or any other maker.

Nikon's firmware is **not included**, in whole or in part. The installer only carries the bytes that change.
