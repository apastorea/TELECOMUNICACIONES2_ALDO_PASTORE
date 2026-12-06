# TB-02 - Evidencia audiovisual

## Fotografía de identidad

| Campo | Valor |
|---|---|
| Identificadores | `IMG-002`; `E00-02-FOTO` |
| Archivo original | `2026-12-05_h00_TB-02_foto_identidad_01.jpeg` |
| Fecha del archivo | 2026-12-05 22:00:46 (UTC-03:00) |
| Formato | JPEG |
| Dimensiones | 1280 x 960 píxeles |
| Tamaño | 149666 bytes |
| SHA-256 | `47787538C9C4B192DF5F115D80403150C212944AA3D8CAE4AA91BA1B8C38B443` |

La fotografía muestra una placa TelosB conectada por USB y la etiqueta física
`TB-02` legible. Por sí sola no demuestra la secuencia temporal del LED.

![Placa TelosB conectada por USB con la etiqueta TB-02 legible](../../../evidencias/imagenes/2026-12-05_h00_TB-02_foto_identidad_01.jpeg)

## Video del patrón LED

| Campo | Valor |
|---|---|
| Identificadores | `VID-006`; `E00-02-LED` |
| Título informado por YouTube | `2026 12 05 h00 TB 02 led patron 01` |
| Plataforma | YouTube |
| Autor informado | Aldo Pastore |
| ID de video | `TVPIYxqgpro` |
| Enlace | [Ver video de TB-02](https://youtu.be/TVPIYxqgpro) |

El endpoint público oEmbed de YouTube confirmó el título, el autor y la
existencia del enlace. La miniatura pública corresponde a la placa etiquetada
`TB-02` y muestra un LED encendido. La secuencia temporal de dos pulsos, pausa y
repetición se fundamenta en la observación directa contemporánea registrada en
`2026-12-05_h00_TB-02_led_observacion_01.md`.

No se registra una huella del video porque sólo se conserva su URL pública, no
una copia original local.

## Dictamen conjunto

**APROBADA** la verificación individual de TB-02 al considerar conjuntamente la
identidad USB, la grabación, UART, dos reinicios, la observación directa del
patrón LED, la fotografía original y el enlace de video aportado por el
operador. Sensores, radio y funciones WSN permanecen diferidos a sus hitos. El
estado global actualizado del Hito 0 se documenta en el README del hito.
