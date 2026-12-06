# Firmware de diagnóstico individual

Firmware del Hito 0 para identificar y verificar los cuatro TelosB, una placa
por vez. No utiliza radio ni sensores.

## Identidad

`NODE_ID` se fija durante la compilación entre 1 y 4. LED0 repite esa cantidad
de pulsos, lo que permite reconocer la placa aunque cambie el puerto serie.

| NODE_ID | Etiqueta inicial | Rol previsto |
|---:|---|---|
| 1 | TB-01 | Sink |
| 2 | TB-02 | Nodo aula 01 |
| 3 | TB-03 | Nodo aula 02 |
| 4 | TB-04 | Nodo aula 03 |

## Compilación en WSL

RIOT rechaza por seguridad los directorios de aplicación que contienen espacios.
Como este proyecto está dentro de `TPF - Telecomunicaciones 2`, el script
`compilar_wsl.sh` copia sólo `Makefile` y `main.c` a un directorio de caché sin
espacios y compila allí. El árbol RIOT no se modifica.

Desde una terminal WSL situada en esta carpeta:

```bash
bash compilar_wsl.sh build 1
```

El número final es el `NODE_ID` y debe estar entre 1 y 4. Por defecto, el
script usa RIOT en `/home/aldop/RIOT` y el compilador en
`/opt/msp430-gcc/bin`. Ambos pueden sustituirse con `RIOTBASE` y
`MSP430_TOOLCHAIN_DIR`.

## Grabación y terminal

Conectar sólo una placa y verificar primero el puerto:

```bash
ls -l /dev/ttyUSB*
bash compilar_wsl.sh flash 1 /dev/ttyUSB0
bash compilar_wsl.sh term 1 /dev/ttyUSB0
```

No ejecutar `term` hasta que termine `flash`. El programador GoodFET y la
aplicación UART pueden utilizar velocidades distintas; la consola RIOT del
firmware queda configurada a 19200 bit/s.

La consola RIOT del TelosB utiliza 19200 bit/s. Ejecutar y registrar:

```text
help
id
uptime
leds 0
leds 1
leds 2
leds all
leds off
leds id
version
```

La interfaz diagnóstica publica solamente `help`, `id`, `uptime`, `leds` y
`version`. Para comprobar un reinicio, presionar el botón físico **RESET** y
confirmar la aparición de un nuevo banner seguida de `id` y `uptime`.

Después de verificar el patrón y la identidad, colocar la etiqueta física antes
de desconectar la placa.
