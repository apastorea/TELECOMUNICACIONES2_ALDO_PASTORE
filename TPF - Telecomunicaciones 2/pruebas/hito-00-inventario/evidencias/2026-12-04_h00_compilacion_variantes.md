# Evidencia de compilación de las cuatro variantes

## Alcance

Esta evidencia valida el código y el entorno de compilación para los cuatro
identificadores lógicos. No demuestra todavía grabación, UART, LED ni estado
físico de ninguna placa.

## Entorno comprobado

| Elemento | Valor |
|---|---|
| Fecha | 2026-12-04 |
| Sistema | Ubuntu 26.04 LTS sobre WSL 2 |
| RIOT | 2026.04, commit `835e7a8b85` |
| Placa objetivo | `telosb` |
| Toolchain | `msp430-elf-gcc 9.3.1.11` |
| GNU Make | 4.4.1 |

El árbol RIOT ya contenía cambios del usuario y no se limpió ni modificó para
esta prueba.

## Procedimiento

Desde WSL, dentro de
`firmware/telosb/diagnostico_individual`, se ejecutó una vez por identificador:

```bash
bash compilar_wsl.sh build 1
bash compilar_wsl.sh build 2
bash compilar_wsl.sh build 3
bash compilar_wsl.sh build 4
```

RIOT no admite espacios en `APPDIR`. Por eso, el script copió únicamente
`Makefile` y `main.c` a
`~/.cache/tpf-teleco2/diagnostico_individual` y compiló allí.

## Resultados

| NODE_ID | text | data | bss | Flash `text+data` | RAM estática `data+bss` | Resultado |
|---:|---:|---:|---:|---:|---:|---|
| 1 | 15740 | 1378 | 1036 | 17118 | 2414 | APROBADA |
| 2 | 15740 | 1378 | 1036 | 17118 | 2414 | APROBADA |
| 3 | 15744 | 1378 | 1036 | 17122 | 2414 | APROBADA |
| 4 | 15740 | 1378 | 1036 | 17118 | 2414 | APROBADA |

Las cuatro variantes terminaron con código de salida cero. La diferencia de
cuatro bytes en `NODE_ID=3` proviene de la optimización del código con una
constante distinta y no cambia el procedimiento de prueba.

## Dictamen

La etapa de compilación queda aprobada para los cuatro IDs. El Hito 0 permanece
abierto hasta conectar cada TelosB, grabar la variante correspondiente y
capturar las evidencias UART y LED.
