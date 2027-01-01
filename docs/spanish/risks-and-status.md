# M-Film para la Nikon D610: riesgos y estado

*Fecha: 1 de enero de 2027 · Autor: handmixed*

M-Film está probado y funciona en una Nikon D610 real con firmware C 1.04, la cámara en la que se ha desarrollado. No se ha probado en ninguna otra.

## Antes de instalar nada

- **Puedes perder la cámara.** Si la instalación se corta, o el archivo tiene un fallo que no hemos visto, puede no volver a encender. No se conoce una forma segura de recuperarla.
- **Solo vale para la Nikon D610 con el firmware C 1.04.** No lo instales en ninguna otra, tampoco en la D600.
- Es un firmware no oficial. Cuenta con perder la garantía, y no esperes ayuda de Nikon.
- La descarga de Nikon tiene sus propias condiciones de uso. Léelas y decide si las aceptas.
- Con el firmware modificado, la cámara ejecuta el `MFILM.BIN` que haya en la tarjeta cada vez que pulsas *Guardar ajustes*. Usa solo archivos de los que te fíes.
- Copia antes todas las fotos de la tarjeta.

Todo se ofrece sin ninguna garantía, como dice la [licencia](../../LICENSE). La decisión y el riesgo son de quien lo instala.

## Qué cambia en el firmware

253 bytes de 12,5 MB: 248 de código nuevo en una zona vacía, 3 de una llamada y 2 de una suma de control. Al terminar *Guardar ajustes*, ese código busca `MFILM.BIN` en la tarjeta. Si no está, la cámara sigue como siempre. El resto de M-Film vive en la tarjeta y se borra de la memoria al apagar.

## Qué se ha probado

Probado y funcionando en la cámara, una D610 con firmware C 1.04:

- Instalar el firmware modificado.
- Reinstalar desde la tarjeta el firmware oficial 1.04 de Nikon, el mismo archivo que se usa para volver atrás. Se hizo antes de instalar el modificado.
- La estantería, los botones y el menú de arriba.
- Cargar carretes de 36 fotos, con sus XMP preparados antes de disparar.
- Crear los XMP de las fotos ya hechas.
- La pantalla en español y en inglés.
- Abrir los XMP en Camera Raw, con Portra 400 y Portra 800.

Sin probar todavía:

- Volver al firmware oficial de Nikon desde el modificado.
- Otras cámaras D610.
- Los demás carretes en Camera Raw. Sus archivos están hechos igual y se han comprobado uno a uno, pero no se han abierto todos en el programa.

## Si algo falla

- **La cámara se bloquea usando M-Film:** apágala. Si no responde, saca la batería. Borra `MFILM.BIN` de la tarjeta desde el ordenador: sin ese archivo, M-Film no arranca.
- **Una versión de pruebas anterior congeló la cámara al hacer una foto, y esa foto se perdió.** Aquella versión se quedaba funcionando mientras disparabas. Esta no: por eso hay que apagar y encender antes de hacer fotos.
- **Quieres volver al firmware de Nikon:** instala el 1.04 oficial desde la tarjeta. La cámara acepta reinstalarlo aunque ya tenga la 1.04, y el firmware modificado no cambia el instalador. Falta confirmarlo partiendo del modificado.
