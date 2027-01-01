# M-Film para la Nikon D610: riesgos y estado

*Fecha: 1 de enero de 2027 · Autor: handmixed*

M-Film está probado y funciona en una Nikon D610 con firmware C 1.04, la cámara en la que se ha desarrollado. No se ha probado en ninguna otra.

## Antes de instalar nada

- **Puedes perder la cámara.** Si la instalación se corta, o el archivo tiene un fallo que no hemos visto, puede no volver a encender. No se conoce una forma segura de recuperarla.
- **Solo vale para la Nikon D610 con el firmware C 1.04.** No lo instales en ninguna otra, tampoco en la D600.
- Es un firmware no oficial. Cuenta con perder la garantía, y no esperes ayuda de Nikon.
- La descarga de Nikon tiene sus propias condiciones de uso. Léelas y decide si las aceptas.
- Con el firmware modificado, la cámara ejecuta el `MFILM.BIN` que haya en la tarjeta cada vez que pulsas *Guardar ajustes*. Usa solo archivos de los que te fíes.
- Copia antes todas las fotos de la tarjeta.

Todo se ofrece sin ninguna garantía, como dice la [licencia](../LICENSE). La decisión y el riesgo son de quien lo instala.

## Qué cambia en el firmware

253 bytes de 12,5 MB: 248 de código nuevo en una zona vacía, 3 de una llamada y 2 de una suma de control. Al terminar *Guardar ajustes*, ese código busca `MFILM.BIN` en la tarjeta. Si no está, la cámara sigue como siempre. El resto de M-Film vive en la tarjeta y se borra de la memoria al apagar.

## Qué se ha probado

| Qué | En una D610 | En el simulador |
| --- | --- | --- |
| Instalar el firmware modificado | Sí, en una cámara | Las comprobaciones del instalador, sí. El borrado y la escritura, no |
| Volver al firmware oficial desde el modificado | **No** | Solo las comprobaciones del instalador |
| Estantería y botones | Sí | Sí |
| XMP para las fotos ya hechas | Sí | Sí |
| XMP preparados antes de disparar | Sí | Sí |
| Abrir el XMP en Camera Raw | Sí, con Portra 400 y Portra 800 | No aplica |
| Menú de arriba hacia los lados | Sí | Sí |
| Carretes de 36 fotos | Sí | Sí |
| Pantalla en inglés | **No** | Sí |
| Los demás carretes en Camera Raw | **No** | Comprobado el archivo, no el programa |

## Si algo falla

- **La cámara se bloquea usando M-Film:** apágala. Si no responde, saca la batería. Borra `MFILM.BIN` de la tarjeta desde el ordenador: sin ese archivo, M-Film no arranca.
- **Una versión de pruebas anterior congeló la cámara al hacer una foto, y esa foto se perdió.** Aquella versión se quedaba funcionando mientras disparabas. Esta no: por eso hay que apagar y encender antes de hacer fotos.
- **Quieres volver al firmware de Nikon:** según lo leído en el firmware, el instalador debería aceptar el 1.04 oficial encima del modificado, pero nadie lo ha probado todavía.
