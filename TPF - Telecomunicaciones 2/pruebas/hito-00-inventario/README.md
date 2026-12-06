# Hito 0 - Inventario y verificación individual de los TelosB

## Estado actual al 2026-12-06

Las cuatro variantes `NODE_ID=1..4` compilan para `BOARD=telosb`. La evidencia
y el consumo de memoria están en
`evidencias/2026-12-04_h00_compilacion_variantes.md`.

TB-01 fue detectada como FTDI `0403:6001`, serie `MFUD5VNF`, grabada con
`NODE_ID=1` y validada mediante UART, comandos, dos reinicios y patrón LED.
Su fotografía original y el enlace al video demostrativo fueron incorporados.
La verificación individual de TB-01 está aprobada.

TB-02 fue detectada como FTDI `0403:6001`, serie `MFUD5W25`, grabada con
`NODE_ID=2` y validada mediante UART, comandos, dos reinicios y el patrón de dos
pulsos. Su fotografía original y el enlace al video demostrativo fueron
incorporados; la verificación individual está aprobada. Los sensores y la radio
permanecen diferidos a los hitos específicos exigidos por el enunciado.

TB-03 fue detectada como FTDI `0403:6001`, serie `MFUD5SIW`, grabada con
`NODE_ID=3` y validada por UART, comandos y dos reinicios. La compilación actual
ocupó 17122 bytes de flash y 2414 bytes de RAM estática. El operador confirmó
los tres pulsos, pausa y repetición; la verificación funcional individual está
aprobada. Su fotografía original y el enlace al video fueron incorporados. El
resultado individual de TB-03 permanece aprobado.

TB-04 fue identificada como FTDI `0403:6001`, serie `MFTFIXM8`, grabada con
`NODE_ID=4` y validada a 19200 bit/s mediante todos los comandos del diagnóstico
y dos arranques físicos. El patrón de cuatro pulsos, la fotografía `IMG-004` y
el video `VID-008` quedaron incorporados. La placa está aprobada. Con las cuatro
filas completas, el **Hito 0 queda cerrado**.

## Propósito

Identificar físicamente los cuatro TelosB disponibles y comprobar cada placa por
separado antes de asignarle un rol en la WSN. Este hito reduce el riesgo de
grabar el firmware equivocado, confundir puertos o integrar una placa con una
falla previa.

## Resultado esperado

Al terminar deben existir:

- cuatro placas con etiquetas físicas inequívocas `TB-01` a `TB-04`;
- un puerto serie registrado para cada conexión individual;
- una ejecución comprobada del firmware de diagnóstico en cada placa;
- evidencia de salida UART y LED por placa;
- una asignación inicial de roles: un *sink* y tres nodos de aula;
- el inventario y la tabla de resultados completos, sin datos inferidos.

## Material necesario

- 4 placas TelosB;
- cable USB de datos conocido como funcional;
- equipo con RIOT y toolchain MSP430;
- método de grabación utilizado en los laboratorios;
- cuatro etiquetas removibles o cinta y marcador;
- terminal serie y herramienta para capturas.

## Convención de identificación

La etiqueta física identifica la placa y no cambia aunque luego cambie su rol.

| Etiqueta | Rol inicial propuesto | ID lógico propuesto | Ubicación |
|---|---|---:|---|
| TB-01 | Sink | 1 | Equipo servidor |
| TB-02 | Nodo de aula | 2 | Aula 01 |
| TB-03 | Nodo de aula | 3 | Aula 02 |
| TB-04 | Nodo de aula | 4 | Aula 03 |

La asignación es una propuesta de trabajo. Registrar cualquier cambio en
`inventario_telosb.csv` antes de compilar o grabar.

## Procedimiento

### 1. Preparar el puesto

1. Desconectar todos los TelosB.
2. Cerrar terminales que puedan retener un puerto serie.
3. Verificar el cable USB con un dispositivo conocido.
4. Preparar una carpeta de evidencias sin resultados anteriores mezclados.

### 2. Identificar una placa

Repetir el procedimiento completo para una sola placa a la vez:

1. Colocar la etiqueta física `TB-0N`.
2. Fotografiar la placa y su etiqueta.
3. Conectar únicamente esa placa.
4. registrar el puerto detectado y los identificadores disponibles del sistema;
5. anotar cualquier daño, soldadura, conector flojo o LED anómalo.

En Windows con WSL 2, mantener Ubuntu abierta y ejecutar en PowerShell con
privilegios:

```powershell
usbipd list
usbipd bind --busid <BUSID>
usbipd attach --wsl --busid <BUSID>
```

`bind` sólo es necesario si el dispositivo aparece como `Not shared`. Antes
de adjuntar se debe verificar el `VID:PID` y el nuevo `BUSID` por diferencia;
no seleccionar un puerto sólo por su número COM. Para la verificación de una
placa por vez se prefiere el adjunto único. La opción `--auto-attach` mantiene
un proceso persistente y debe detenerse antes de cambiar de TelosB.

Confirmar dentro de WSL:

```bash
ls -l /dev/ttyUSB*
udevadm info --query=property --name=/dev/ttyUSB0
```

Registrar también el enlace estable de `/dev/serial/by-id/`, cuando exista.

### 3. Compilar el diagnóstico

1. Configurar el identificador lógico correspondiente a la etiqueta.
2. Registrar la revisión de RIOT y la versión del compilador.
3. Compilar para `BOARD=telosb`.
4. Conservar el resumen de memoria informado por la compilación.
5. Guardar el comando y la salida completa.

Comando comprobado, ejecutado desde
`firmware/telosb/diagnostico_individual` dentro de WSL:

```bash
bash compilar_wsl.sh build 1
```

Sustituir `1` por el ID correspondiente. El script evita la restricción de
espacios en `APPDIR` sin modificar el árbol RIOT.

No continuar si el firmware no contiene una identificación visible por UART.

### 4. Grabar y observar

1. Confirmar por segunda vez que sólo esté conectada la placa correcta.
2. Grabar el firmware.
3. Reiniciar la placa.
4. Abrir la terminal con la velocidad documentada.
5. comprobar que la UART informa etiqueta o ID, versión del diagnóstico y
   estado de arranque;
6. comprobar la secuencia de LED definida por el firmware;
7. ejecutar cada comando de diagnóstico disponible;
8. reiniciar de nuevo y confirmar que el comportamiento se repite.

Para iniciar una sesión de terminal:

```bash
PYTERMLOGDIR=/tmp/tpf-h00-uart \
PYTERMSESSION=AAAA-MM-DD_TB-0N_uart_01 \
bash compilar_wsl.sh term N /dev/ttyUSB0
```

La evidencia entregable debe comenzar en un banner completo y contener comandos
y respuestas completas. Los flujos temporales que no cumplan ese criterio no se
incorporan al proyecto. Cuando el reinicio eléctrico agrega bytes fuera del
protocolo, se prepara una transcripción validada desde los marcadores completos
del firmware y se registra su huella SHA-256.

### 5. Registrar el resultado

Completar `resultados_hito00.csv` sólo después de aplicar todos los criterios. Si
una prueba no alcanza el resultado esperado, mantener la placa como
**OBSERVADA** o **NO APROBADA** y repetir el procedimiento completo antes de
generar un entregable definitivo.

## Evidencia mínima por placa

| Código | Evidencia | Contenido mínimo |
|---|---|---|
| E00-N-FOTO | Fotografía | Placa completa y etiqueta física legible |
| E00-N-COMP | Registro de compilación | Comando, revisión de RIOT, compilador y memoria |
| E00-N-FLASH | Registro de grabación | Placa/puerto objetivo y resultado |
| E00-N-UART | Captura UART | Identidad, arranque y respuesta de comandos |
| E00-N-LED | Foto o video corto | Secuencia de LED definida por el diagnóstico |

`N` corresponde al número de placa. Ejemplo:

```text
2026-12-04_h00_TB-02_uart_arranque_01.png
```

## Criterios de aprobación por placa

Una placa queda **APROBADA** únicamente cuando:

- el sistema la detecta de forma repetible;
- el firmware compila y se graba sin errores;
- la UART muestra el ID correcto después de dos reinicios;
- la secuencia de LED coincide con la especificación del diagnóstico;
- los comandos básicos responden sin bloquear el sistema;
- las evidencias mínimas están guardadas y referenciadas;
- no existe una anomalía física que invalide su uso previsto.

Usar **OBSERVADA** cuando la placa funciona con una anomalía que todavía debe
analizarse, y **NO APROBADA** cuando falla un criterio obligatorio. No utilizar
“aprobada” por ausencia de prueba.

## Criterio de cierre del Hito 0

El hito cierra cuando las cuatro filas tienen resultado, las placas utilizables
poseen rol e ID inequívocos y existe al menos una placa aprobada para cada rol
necesario. Si una placa queda no aprobada, documentar el impacto sobre el alcance
antes de iniciar la WSN.

## Archivos

- `inventario_telosb.csv`: identidad física y asignación estable.
- `resultados_hito00.csv`: ejecución y dictamen por placa.
- `evidencias/README.md`: índice de archivos probatorios.

### Accesos directos de TB-04

- [Acta de verificación](evidencias/2026-12-06_h00_TB-04_verificacion_01.md)
- [Evidencia audiovisual](evidencias/2026-12-06_h00_TB-04_evidencia_audiovisual_01.md)
- [Detección USB](evidencias/2026-12-06_h00_TB-04_deteccion_usb_01.log)
- [Grabación](evidencias/2026-12-06_h00_TB-04_flash_01.log)
- [UART validada](evidencias/2026-12-06_h00_TB-04_uart_validada_01.txt)
