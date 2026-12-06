# TB-03 - Detección, compilación y grabación

## Identidad del dispositivo

| Campo | Valor observado |
|---|---|
| Fecha/hora | 2026-12-05 22:21-22:24 (UTC-03:00) |
| Etiqueta asignada | TB-03 |
| Identificador lógico | `NODE_ID=3` |
| Rol previsto | Nodo de aula |
| Asociación lógica actual | `aula_02`; aula física definitiva pendiente |
| Windows | COM6 |
| WSL | `/dev/ttyUSB0` |
| BUSID | `4-2` |
| VID:PID | `0403:6001` |
| Fabricante | FTDI |
| Modelo informado por udev | `MTM-CM5000MSP` |
| Serie USB | `MFUD5SIW` |
| Enlace estable | `/dev/serial/by-id/usb-FTDI_MTM-CM5000MSP_MFUD5SIW-if00-port0` |
| Permisos en WSL | `root:dialout`, modo `660` |

La placa fue identificada antes de escribirla. Su serie `MFUD5SIW` es distinta
de las series `MFUD5VNF` de TB-01 y `MFUD5W25` de TB-02.

## Entorno reproducible

| Elemento | Valor |
|---|---|
| Placa objetivo | `BOARD=telosb` |
| RIOT | `2026.04`, revisión `835e7a8b85f37dd8657db6ac1880f375fc097403` |
| Estado del árbol RIOT | `git describe` informó `2026.04-dirty` |
| Compilador | `msp430-elf-gcc 9.3.1.11` |
| UART de la aplicación | 9600 bit/s |

El sufijo `dirty` se conserva como parte del estado observado y no se oculta.
La revisión exacta quedó registrada antes de compilar. `git status --short`
mostró una modificación preexistente en
`sys/test_utils/netdev_ieee802154_minimal/netdev_ieee802154_minimal.c` y los
directorios no versionados `examples/lab3_multihop/`, `examples/telosb_rx/` y
`examples/telosb_tx/`. No se alteraron ni eliminaron esos antecedentes durante
esta prueba; la aplicación de diagnóstico se compiló en el directorio externo
`~/.cache/tpf-teleco2/diagnostico_individual`.

## Comando de grabación

```bash
bash compilar_wsl.sh flash 3 /dev/ttyUSB0
```

El script compiló nuevamente `NODE_ID=3` y utilizó GoodFET con la opción
`--telosb`. La salida cruda de 22:23:15 a 22:23:31 se conserva en
`2026-12-05_h00_TB-03_flash_01.log`.

## Uso de memoria

| Sección | Bytes |
|---|---:|
| text | 15744 |
| data | 1378 |
| bss | 1036 |
| Flash calculada (`text+data`) | 17122 |
| RAM estática calculada (`data+bss`) | 2414 |

## Resultado de GoodFET

```text
MSP430 Bootstrap Loader Version: 1.39-goodfet-8
Mass Erase...
Current bootstrap loader version: 1.61 (Device ID: f16c)
Changing baudrate to 38400 ...
Program ...
17122 bytes programmed.
Reset device ...
```

El proceso terminó correctamente y el código `TPF_FLASH_EXIT=0` fue observado
en consola después del `tee`; por ello no forma parte del log crudo. Los 38400
bit/s pertenecen a la comunicación interna del programador; el firmware de
aplicación utiliza UART a 9600 bit/s.

## Integridad de los artefactos

| Archivo | Tamaño | SHA-256 |
|---|---:|---|
| `tpf_telosb_diagnostico.hex` | 48279 bytes | `e0438c519d98e764b81070057b405908948062044b7932164bf7c6cc515f79da` |
| `tpf_telosb_diagnostico.elf` | 613364 bytes | `8c582b11011b493fb730838ba9426436c26df565372be8a2526538d84471659c` |
| `2026-12-05_h00_TB-03_flash_01.log` | 3888 bytes | `909572f8b68393b2e0080f4f6c0a5f581f411c97f829a14ca596268b0da5a020` |

## Dictamen

**APROBADA** la detección, compilación y grabación de TB-03. Este dictamen sólo
cubre esas operaciones y no valida por sí solo el patrón LED. La observación
posterior quedó aprobada en `2026-12-05_h00_TB-03_led_observacion_01.md`.
Sensores, radio y funciones de la WSN permanecen diferidos.
