# M-Film for the Nikon D610

**[Leer en español](README.md)**

**Tested and working on a Nikon D610 with firmware C 1.04.**

An adaptation of [M-Film](https://github.com/HNGSeries/mfilm-canon-film-simulation), by HNGSeries, to the Nikon D610. Choose a film on the camera's screen, shoot in NEF, and every photo gets an XMP file beside it that Camera Raw opens with that film's colour already applied. The NEF is never modified.

![The film shelf on the D610's screen (simulator image)](docs/imagenes/shelf-english.png)

> **Risk:** you have to install a modified firmware. It can leave the camera unusable, and there is no known safe way to recover it. It works on the D610 it was developed on, and has not been tried on others yet. Read [Risks and status](docs/en/risks-and-status.md) before you start.

## Documentation

- [Risks and status](docs/en/risks-and-status.md): what can go wrong, what has been tested on a camera and what only in the simulator.
- [Installation](docs/en/installation.md): create the firmware from Nikon's official one, install it and prepare the card.
- [Use](docs/en/use.md): choose films, shoot, and open the photos in Camera Raw.
- [Development](docs/en/development.md): how it works inside and how to build it.
- [Licences and credits](docs/en/licences.md): who made each part and how it may be used.

## Folders

- [`instalador/`](instalador): creates the modified firmware on your computer. It contains no Nikon firmware.
- [`card-english/`](card-english): the seven files that go on the memory card, with the camera screens in English.
- [`card-spanish/`](card-spanish): the eight files for the screens in Spanish.
- [`codigo/`](codigo): the source code.

## Status

Tested and working on one Nikon D610 with firmware C 1.04: installation, the shelf, the top menu, 36-photo rolls and automatic XMP files. That camera runs the Spanish screens. The English ones are the same program with different text, and so far have only been tested in the simulator. Still to do: try it on more cameras, and check going back to Nikon's firmware.
