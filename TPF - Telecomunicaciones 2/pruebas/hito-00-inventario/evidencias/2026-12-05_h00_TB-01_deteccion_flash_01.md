# TB-01 - Detección, compilación y grabación

## Identidad del dispositivo

| Campo | Valor observado |
|---|---|
| Fecha/hora | 2026-12-05 20:33-20:35 (UTC-03:00) |
| Etiqueta asignada | TB-01 |
| Rol previsto | Sink |
| Windows | COM8 |
| WSL | `/dev/ttyUSB0` |
| BUSID | `4-2` |
| VID:PID | `0403:6001` |
| Fabricante | FTDI |
| Modelo informado por udev | `MTM-CM5000MSP` |
| Serie USB | `MFUD5VNF` |
| Enlace estable | `/dev/serial/by-id/usb-FTDI_MTM-CM5000MSP_MFUD5VNF-if00-port0` |

La identidad fue comprobada por diferencia en `usbipd list` y confirmada con
`udevadm info` dentro de WSL antes de escribir el dispositivo.

## Comando de grabación

```bash
bash compilar_wsl.sh flash 1 /dev/ttyUSB0
```

El script compiló `NODE_ID=1` para `BOARD=telosb` y utilizó GoodFET con la
opción `--telosb`.

## Resultado de compilación

| Sección | Bytes |
|---|---:|
| text | 15740 |
| data | 1378 |
| bss | 1036 |
| Flash calculada (`text+data`) | 17118 |
| RAM estática calculada (`data+bss`) | 2414 |

## Resultado de GoodFET

```text
MSP430 Bootstrap Loader Version: 1.39-goodfet-8
Mass Erase...
Current bootstrap loader version: 1.61 (Device ID: f16c)
Changing baudrate to 38400 ...
Program ...
17118 bytes programmed.
Reset device ...
```

El proceso terminó con código de salida cero.

## Integridad del firmware grabado

| Archivo | SHA-256 |
|---|---|
| `tpf_telosb_diagnostico.hex` | `06dd3ad463cfab04b7f1cc77ec69647cc4f5aa24786ea4bc02b520a0cc777084` |
| `tpf_telosb_diagnostico.elf` | `e5c793c25fd250bf73a9a9ac05abc779394511afa7ed75cca359df102fa708a3` |

## Dictamen

**APROBADA** la detección, compilación y grabación de TB-01. La velocidad
interna de 38400 bit/s pertenece al programador GoodFET; la aplicación se
verificó posteriormente mediante UART a 9600 bit/s.
