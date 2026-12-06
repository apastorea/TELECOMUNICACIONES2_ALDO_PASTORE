# TB-02 - Detección, compilación y grabación

## Identidad del dispositivo

| Campo | Valor observado |
|---|---|
| Fecha/hora | 2026-12-05 21:31-21:34 (UTC-03:00) |
| Etiqueta asignada | TB-02 |
| Identificador lógico | `NODE_ID=2` |
| Rol previsto | Nodo de aula |
| Asociación lógica actual | `aula_01`; aula física definitiva pendiente |
| Windows | COM7 |
| WSL | `/dev/ttyUSB0` |
| BUSID | `4-2` |
| VID:PID | `0403:6001` |
| Fabricante | FTDI |
| Modelo informado por udev | `MTM-CM5000MSP` |
| Serie USB | `MFUD5W25` |
| Enlace estable | `/dev/serial/by-id/usb-FTDI_MTM-CM5000MSP_MFUD5W25-if00-port0` |
| Permisos en WSL | `root:dialout`, modo `660` |

La placa fue identificada antes de escribirla. Su serie `MFUD5W25` es distinta
de la serie `MFUD5VNF` registrada para TB-01.

## Entorno reproducible

| Elemento | Valor |
|---|---|
| Placa objetivo | `BOARD=telosb` |
| RIOT | `2026.04`, revisión `835e7a8b85f3` |
| Compilador | `msp430-elf-gcc 9.3.1.11` |
| UART de la aplicación | 9600 bit/s |

## Comando de grabación

```bash
bash compilar_wsl.sh flash 2 /dev/ttyUSB0
```

El script compiló `NODE_ID=2` y utilizó GoodFET con la opción `--telosb`.

## Uso de memoria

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

El proceso terminó correctamente. Los 38400 bit/s pertenecen a la comunicación
interna del programador; el firmware de aplicación utiliza UART a 9600 bit/s.

## Integridad del firmware grabado

| Archivo | SHA-256 |
|---|---|
| `tpf_telosb_diagnostico.hex` | `89314b95d34e950e64e3e04cca831d19f5ca69b1de36dea497e8b6b485ed67fd` |
| `tpf_telosb_diagnostico.elf` | `a485b6c4342bb2492374fcd73c8e17fd4e7caa5a96c417dec372fcd450694155` |

## Dictamen

**APROBADA** la detección, compilación y grabación de TB-02. Este dictamen sólo
cubre el diagnóstico individual; no valida todavía sensores, radio ni funciones
de la WSN.
