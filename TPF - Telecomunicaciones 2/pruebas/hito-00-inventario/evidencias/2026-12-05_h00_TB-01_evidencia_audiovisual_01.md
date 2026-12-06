# TB-01 - Evidencia audiovisual

## Fotografía de identidad

| Campo | Valor |
|---|---|
| Identificadores | `IMG-001`; `E00-01-FOTO` |
| Archivo original | `2026-12-05_h00_TB-01_foto_identidad_01.jpeg` |
| Fecha del archivo | 2026-12-05 21:08:22 (UTC-03:00) |
| Formato | JPEG |
| Dimensiones | 4032 x 3024 píxeles |
| Tamaño | 981013 bytes |
| SHA-256 | `40A91EAF989F58F37CC7B4124C1DE81DF6C3891CDA80AD4E861BEE0B403F5183` |

La fotografía muestra una placa TelosB conectada por USB y la etiqueta física
`TB-01` legible. Por sí sola no demuestra la secuencia temporal del LED.

![Placa TelosB conectada por USB con la etiqueta TB-01 legible](../../../evidencias/imagenes/2026-12-05_h00_TB-01_foto_identidad_01.jpeg)

## Video del patrón LED

| Campo | Valor |
|---|---|
| Identificadores | `VID-001`; `E00-01-LED` |
| Título | `2026-12-05_h00_TB-01_led_patron_01` |
| Plataforma | YouTube |
| Autor informado | Aldo Pastore |
| ID de video | `QrYDzKOOjjw` |
| Enlace | [Ver video de TB-01](https://youtu.be/QrYDzKOOjjw) |

El endpoint público oEmbed de YouTube confirmó el título, el autor y la
existencia del enlace. La miniatura pública corresponde a la placa etiquetada
`TB-01` y muestra un LED encendido. El reproductor no pudo revisarse de manera
automatizada debido al control CAPTCHA de YouTube; por ello, la comprobación de
la secuencia temporal se fundamenta en la observación directa contemporánea
registrada en `2026-12-05_h00_TB-01_led_observacion_01.md`.

No se registra una huella del video porque sólo se conserva su URL pública, no
una copia original local.

## Dictamen conjunto

**APROBADA** la verificación individual de TB-01 al considerar conjuntamente la
identidad USB, la grabación, UART, dos reinicios, la observación directa del
patrón LED, la fotografía original y el enlace de video aportado por el
operador. El estado global actualizado del Hito 0 se documenta en el README del
hito.
