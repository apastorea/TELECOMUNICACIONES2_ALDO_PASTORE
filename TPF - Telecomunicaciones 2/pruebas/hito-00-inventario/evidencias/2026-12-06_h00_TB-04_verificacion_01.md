# TB-04 - Verificación individual

## Resultado

**APROBADA.** La placa fue identificada, grabada y verificada mediante UART y
dos arranques físicos. El diagnóstico utiliza `NODE_ID=4` y 19200 bit/s.

## Identidad

| Campo | Valor |
|---|---|
| Etiqueta física | `TB-04` |
| VID:PID | `0403:6001` |
| Fabricante / modelo | FTDI / `MTM-CM5000MSP` |
| Serie USB | `MFTFIXM8` |
| Puerto de la sesión | `/dev/ttyUSB0` |
| Enlace estable | `/dev/serial/by-id/usb-FTDI_MTM-CM5000MSP_MFTFIXM8-if00-port0` |
| Rol previsto | Nodo de aula 03 |

La detección completa está en
`2026-12-06_h00_TB-04_deteccion_usb_01.log` (`E00-04-USB`).

## Compilación y grabación

| Región | Bytes |
|---|---:|
| `text` | 15664 |
| `data` | 1260 |
| `bss` | 1036 |
| Flash programada (`text + data`) | 16924 |
| RAM estática (`data + bss`) | 2296 |

La herramienta GoodFET 1.39-goodfet-8 reconoció el dispositivo `f16c`, informó
la versión 1.61 del cargador de arranque del equipo, programó 16924 bytes y
emitió `Reset device`. La salida completa está en
`2026-12-06_h00_TB-04_flash_01.log` (`E00-04-COMP` y `E00-04-FLASH`).

## UART y reinicios

La transcripción validada
`2026-12-06_h00_TB-04_uart_validada_01.txt` contiene:

- banner RIOT `2026.04`, `NODE_ID=4`, MSP430F1611 y UART a 19200 bit/s;
- respuestas completas a `help`, `id`, `uptime`, `leds 0`, `leds 1`,
  `leds 2`, `leds all`, `leds off`, `leds id` y `version`;
- un primer arranque físico a las 12:42:46;
- un segundo arranque físico a las 12:47:11;
- confirmación posterior mediante `id` y `uptime`.

Esta evidencia corresponde a `E00-04-UART` y `E00-04-RESET`.

## Integridad

| Archivo | Bytes | SHA-256 |
|---|---:|---|
| `2026-12-06_h00_TB-04_deteccion_usb_01.log` | 1193 | `3277F6F058E46AEA25901ADA3835106937D05D7341652F14F29CD2FD388267BA` |
| `2026-12-06_h00_TB-04_flash_01.log` | 3656 | `BBB6825906ABEE7BAD7909A12E91971358238A7C713E6DA95A37AA4180070A09` |
| `2026-12-06_h00_TB-04_uart_validada_01.txt` | 2787 | `88D23FB9A14B8F758580023F7DB5866749675B2F8BF5CC3D5A317DF138ABE738` |

## Alcance

La prueba confirma identidad, compilación, grabación, UART, comandos y patrón
de identificación. Los sensores y la comunicación IEEE 802.15.4 se verificarán
en los hitos correspondientes de la WSN.

## Trazabilidad frente al enunciado

Esta matriz constituye la evidencia `E00-04-REQ`.

| Aspecto aplicable en este hito | Estado | Evidencia |
|---|---|---|
| Identificación física y lógica del TelosB | Verificado | `E00-04-FOTO`, `E00-04-USB`, `E00-04-UART` |
| Compilación y grabación de firmware RIOT | Verificado | `E00-04-COMP`, `E00-04-FLASH` |
| Arranque repetible y comandos de diagnóstico | Verificado | `E00-04-UART`, `E00-04-RESET` |
| Patrón visual propio de `NODE_ID=4` | Verificado | `E00-04-LED-OBS`, `E00-04-LED` |
| Sensores, radio IEEE 802.15.4 y operación WSN | Diferido | Se verificará en los hitos de sensores y red |
