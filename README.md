# M-Film para la Nikon D610

**[Read this in English](README.en.md)**: installation guide and camera screens in English.

**Probado y funcionando en una Nikon D610 con firmware C 1.04.**

Adaptación de [M-Film](https://github.com/HNGSeries/mfilm-canon-film-simulation), de HNGSeries, a la Nikon D610. Eliges un carrete en la pantalla de la cámara, haces tus fotos en NEF y cada una queda con un archivo XMP al lado que Camera Raw abre ya con el color de esa película. El NEF no se modifica.

![La estantería de carretes en la pantalla de la D610 (imagen del simulador)](docs/imagenes/estanteria.png)

> **Riesgo:** hay que instalar un firmware modificado. Puede dejar la cámara inservible, y no se conoce una forma segura de recuperarla. Funciona en la D610 en la que se ha desarrollado, y todavía no se ha probado en otras. Lee [Riesgos y estado](docs/riesgos-y-estado.md) antes de empezar.

## Documentación

- [Riesgos y estado](docs/riesgos-y-estado.md): qué puede salir mal, qué se ha probado en una cámara y qué solo en el simulador.
- [Instalación](docs/instalacion.md): crear el firmware a partir del oficial de Nikon, instalarlo y preparar la tarjeta.
- [Uso](docs/uso.md): elegir carretes, disparar y abrir las fotos en Camera Raw.
- [Desarrollo](docs/desarrollo.md): cómo funciona por dentro y cómo compilarlo.
- [Licencias y créditos](docs/licencias.md): de quién es cada parte y en qué condiciones se puede usar.

## Carpetas

- [`instalador/`](instalador): crea el firmware modificado en tu ordenador. No contiene firmware de Nikon.
- [`card-spanish/`](card-spanish): los ocho archivos que van en la tarjeta de memoria, con la pantalla de la cámara en español.
- [`card-english/`](card-english): los siete archivos para tener la pantalla en inglés.
- [`codigo/`](codigo): el código fuente.

## Documento oficial

Este repositorio es la versión oficial del proyecto: cualquier cambio en el código, los archivos de la tarjeta o los documentos se hace aquí.

## Estado

Probado y funcionando en una Nikon D610 con firmware C 1.04: la instalación, la estantería, el menú de arriba, los carretes de 36 fotos y los XMP automáticos. La versión con la pantalla en inglés es el mismo programa con otros textos, y de momento solo se ha probado en el simulador. Falta probarlo en más cámaras y comprobar la vuelta al firmware de Nikon.
