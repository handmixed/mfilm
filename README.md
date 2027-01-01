# M-Film for the Nikon D610

[Instalar en español](docs/spanish/installation.md)

**Tested and working on a real Nikon D610 with firmware C 1.04, in English and in Spanish.**

An adaptation of [M-Film](https://github.com/HNGSeries/mfilm-canon-film-simulation), by HNGSeries, to the Nikon D610. Choose a film on the camera's screen, shoot in NEF, and every photo gets an XMP file beside it that Camera Raw opens with that film's colour already applied. The NEF is never modified.

![The film shelf on the D610's screen](docs/images/shelf-english.png)

> **Risk:** you have to install a modified firmware. It can leave the camera unusable, and there is no known safe way to recover one that no longer starts. It works on the D610 it was developed on, and has not been tried on others yet. Read [Risks and status](docs/risks-and-status.md) before you start.

## Documentation

- [Risks and status](docs/risks-and-status.md): what can go wrong, what has been tested on a camera and what has not.
- [Installation](docs/installation.md): create the firmware from Nikon's official one, install it and prepare the card.
- [Use](docs/use.md): choose films, shoot, and open the photos in Camera Raw.
- [Development](docs/development.md): how it works inside and how to build it.
- [Licences and credits](docs/licences.md): who made each part and how it may be used.

In Spanish there is what you need to install and use it: [instalación](docs/spanish/installation.md), [uso](docs/spanish/use.md) and [riesgos y estado](docs/spanish/risks-and-status.md).

## Folders

- [`installer/`](installer): creates the modified firmware on your computer. It contains no Nikon firmware.
- [`card-english/`](card-english): the seven files that go on the memory card, with the camera screens in English.
- [`card-spanish/`](card-spanish): the eight files for the screens in Spanish.
- [`code/`](code): the source code.

## Status

Tested and working on one Nikon D610 with firmware C 1.04: installation, going back to Nikon's firmware, the shelf, the top menu, 36-photo rolls and automatic XMP files. All of it on the camera itself, with the screens in English and in Spanish. Still to do: try it on more cameras.

## Official version

This repository is the official version of the project: every change to the code, the card files or the documents is made here.
