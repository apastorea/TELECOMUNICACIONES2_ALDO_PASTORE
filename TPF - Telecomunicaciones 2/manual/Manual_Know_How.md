# Manual know-how del TPF de Telecomunicaciones 2

> Documento vivo de trabajo. Registra cómo reproducir el proyecto, las decisiones
> tomadas, los problemas encontrados y su resolución. No reemplaza al informe
> académico: explica el proceso operativo con suficiente detalle para repetirlo.

## Control del documento

| Campo | Valor |
|---|---|
| Proyecto | Redes inalámbricas de sensores e IoT |
| Autor | Aldo Pastore |
| Asignatura | Telecomunicaciones 2 |
| Estado | Borrador evolutivo |
| Última actualización | 2026-12-06 |
| Hardware confirmado | 4 placas TelosB y Arduino Nano ESP32 |
| Nodo Wi-Fi | Arduino Nano ESP32 con ESPHome |

## Índice

1. [Cómo utilizar este manual](#1-cómo-utilizar-este-manual)
2. [Alcance y arquitectura](#2-alcance-y-arquitectura)
3. [Inventario y prerrequisitos](#3-inventario-y-prerrequisitos)
4. [Convenciones del proyecto](#4-convenciones-del-proyecto)
5. [Flujo general de trabajo](#5-flujo-general-de-trabajo)
6. [Preparación del entorno](#6-preparación-del-entorno)
7. [Verificación individual de los TelosB](#7-verificación-individual-de-los-telosb)
8. [Desarrollo incremental de la WSN](#8-desarrollo-incremental-de-la-wsn)
9. [Pasarela serie-MQTT](#9-pasarela-serie-mqtt)
10. [Mosquitto y Home Assistant](#10-mosquitto-y-home-assistant)
11. [Nodo ESPHome](#11-nodo-esphome)
12. [Ensayos y análisis](#12-ensayos-y-análisis)
13. [Evidencias, imágenes y videos](#13-evidencias-imágenes-y-videos)
14. [Resolución de problemas](#14-resolución-de-problemas)
15. [Registro de decisiones](#15-registro-de-decisiones)
16. [Bitácora de cambios](#16-bitácora-de-cambios)

## 1. Cómo utilizar este manual

Cada actividad debe documentarse en el momento en que se realiza:

1. Anotar el objetivo y la configuración utilizada.
2. Ejecutar una prueba pequeña y observable.
3. Conservar comandos, versiones y parámetros efectivos.
4. Incorporar al proyecto únicamente evidencias completas y verificables.
5. Mantener como pendiente u observada toda función que todavía no cumpla el
   criterio definido.
6. Incorporar la solución comprobada a la sección correspondiente.

Las instrucciones todavía no verificadas se marcan como **Pendiente de
validación**. Una instrucción pasa a **Validada** sólo después de repetirla y
guardar evidencia.

## 2. Alcance y arquitectura

El sistema utilizará exactamente cuatro TelosB:

- tres nodos de aula que miden variables ambientales y también pueden reenviar
  mensajes de otros nodos;
- un TelosB *sink* conectado por USB al equipo servidor.

La WSN transportará sus datos mediante IEEE 802.15.4 y RIOT. El *sink* entregará
los mensajes por el puerto serie a una pasarela que los validará y publicará en
Mosquitto. Home Assistant presentará las mediciones y automatizaciones. Un nodo
Wi-Fi independiente se integrará por la API nativa de ESPHome.

```text
TelosB de aula ── IEEE 802.15.4 / multisalto ──> TelosB sink
                                                        │
                                                        │ USB serie
                                                        v
                                              Pasarela serie-MQTT
                                                        │
                                                        v
                                      Mosquitto ──> Home Assistant
                                                        ^
                                                        │ API nativa
                                              Arduino Nano ESP32
```

## 3. Inventario y prerrequisitos

### 3.1 Hardware confirmado

| Cantidad | Elemento | Función prevista | Estado de verificación |
|---:|---|---|---|
| 4 | TelosB | 3 nodos de aula y 1 sink | Verificación individual completa |
| 1 | Equipo servidor | Docker, pasarela y Home Assistant | Pendiente de caracterización |
| 1 | Nodo Wi-Fi | ESPHome | Arduino Nano ESP32 confirmado |
| Por definir | Sensores/cables | Temperatura, humedad, luz y alimentación | Pendiente de inventario |

### 3.2 Software por registrar

Completar esta tabla con las versiones realmente utilizadas:

| Componente | Versión | Fuente/instalación | Fecha verificada |
|---|---|---|---|
| RIOT | 2026.04, commit `835e7a8b85` | `/home/aldop/RIOT` en WSL | 2026-12-04 |
| Toolchain MSP430 | `msp430-elf-gcc 9.3.1.11` | `/opt/msp430-gcc/bin` | 2026-12-04 |
| Docker / Compose | Pendiente | Pendiente | Pendiente |
| Mosquitto | Pendiente | Pendiente | Pendiente |
| Home Assistant | Pendiente | Pendiente | Pendiente |
| ESPHome | Pendiente | Pendiente | Pendiente |
| Python | Pendiente | Pendiente | Pendiente |

## 4. Convenciones del proyecto

### 4.1 Identificadores sugeridos

La asignación definitiva debe coincidir con las etiquetas físicas:

| Rol | Identificador lógico sugerido | Etiqueta física | Aula |
|---|---:|---|---|
| Sink | 1 | TB-01 | Servidor |
| Nodo de aula | 2 | TB-02 | aula_01 |
| Nodo de aula | 3 | TB-03 | aula_02 |
| Nodo de aula | 4 | TB-04 | aula_03 |

No grabar una placa hasta verificar su puerto y etiqueta. Con sólo cuatro
TelosB disponibles, sobrescribir el firmware equivocado interrumpe el ensayo
completo.

### 4.2 Nombres de evidencias

Usar nombres descriptivos y ordenables:

```text
AAAA-MM-DD_hito_dispositivo_prueba_numero.ext
```

Ejemplos:

```text
2026-12-04_h01_telosb-02_uart_01.png
2026-12-04_h03_red-completa_cambio-padre_01.mp4
2026-12-04_h03_red-completa_datos-crudos_01.csv
```

### 4.3 Estados de una actividad

- **Pendiente:** no iniciada.
- **En curso:** existe trabajo parcial, todavía no reproducible.
- **Validada:** repetida con evidencia y resultado coherente.
- **Bloqueada:** requiere hardware, autorización o información externa.

## 5. Flujo general de trabajo

Cada hito sigue el mismo ciclo:

```text
Definir prueba -> implementar -> compilar -> cargar -> observar
       ^                                              |
       |                                              v
documentar solución <- analizar evidencia <- registrar datos
```

No integrar dos funciones nuevas simultáneamente si cada una puede ensayarse por
separado. Primero se valida el enlace simple; después se agregan ACK, vecinos,
rutas dinámicas y, finalmente, la cadena MQTT/Home Assistant.

## 6. Preparación del entorno

### 6.1 Lista de comprobación

- [x] Confirmar sistema operativo y método de acceso a RIOT: Ubuntu 26.04 en WSL 2.
- [x] Registrar la revisión exacta de RIOT: 2026.04, commit `835e7a8b85`.
- [x] Confirmar que `BOARD=telosb` compila el diagnóstico individual.
- [x] Identificar los cuatro puertos serie o enlaces estables `by-id`.
- [x] Etiquetar físicamente cada placa.
- [x] Verificar el procedimiento de grabación y reinicio.
- [x] Guardar el primer registro de compilación.
- [x] Guardar la primera captura UART.

### 6.2 Registro de comandos

El comando comprobado para el diagnóstico es:

```bash
# Ejecutar desde firmware/telosb/diagnostico_individual dentro de WSL
bash compilar_wsl.sh build 1
```

La compilación directa desde la carpeta del proyecto falla porque RIOT no
admite espacios en `APPDIR`. El script usa
`~/.cache/tpf-teleco2/diagnostico_individual`, conserva el código fuente en el
repositorio y no altera `/home/aldop/RIOT`.

Resultado comprobado el 2026-12-04 para `NODE_ID=1`: `text=15740`,
`data=1378`, `bss=1036`; uso calculado de flash `text+data=17118` bytes y RAM
estática `data+bss=2414` bytes. Esto valida la compilación, no la placa física.

Para `pyterm`, `PYTERMLOGDIR` no debe contener espacios porque RIOT pasa esa
ruta como argumento sin conservar las comillas. Usar un directorio temporal y
copiar después el original sin modificarlo:

```bash
PYTERMLOGDIR=/tmp/tpf-h00-uart \
PYTERMSESSION=AAAA-MM-DD_TB-0N_uart_01 \
bash compilar_wsl.sh term N /dev/ttyUSB0
```

## 7. Verificación individual de los TelosB

Antes de construir la red, repetir en cada placa:

1. Conectar una sola placa.
2. Registrar el puerto detectado.
3. Compilar un firmware mínimo con identificación inequívoca.
4. Grabarlo y reiniciar.
5. Confirmar la salida UART y los LED esperados.
6. Verificar radio y sensores disponibles.
7. Registrar el resultado en una tabla.

| TelosB | Puerto | Firmware de prueba | UART | Radio | Sensores | Evidencia |
|---|---|---|---|---|---|---|
| 01 | COM8 / `/dev/ttyUSB0` | Diagnóstico `NODE_ID=1` | Aprobada | Pendiente | Pendiente | `E00-01-*` |
| 02 | COM7 / `/dev/ttyUSB0` | Diagnóstico `NODE_ID=2` | Aprobada | Pendiente | Pendiente | `E00-02-*` |
| 03 | COM6 / `/dev/ttyUSB0` | Diagnóstico `NODE_ID=3` | Aprobada | Pendiente | Pendiente | `E00-03-*`; foto y video incorporados |
| 04 | `/dev/ttyUSB0` / enlace `by-id` | Diagnóstico `NODE_ID=4` a 19200 bit/s | Aprobada | Pendiente | Pendiente | `E00-04-*`; foto y video incorporados |

## 8. Desarrollo incremental de la WSN

### Hito WSN-1: formato de trama y enlace directo

- Definir campos, tamaños, orden de bytes y versión.
- Transmitir una muestra desde un nodo al sink.
- Verificar sesión, secuencia y valores recibidos.
- No utilizar JSON dentro de la trama de radio.

**Criterio de cierre:** el sink recibe y decodifica muestras repetibles de un
nodo, y la pérdida puede estimarse a partir de la secuencia.

### Hito WSN-2: ACK de aplicación y reintentos

- Confirmar la recepción en cada salto.
- Limitar a dos reintentos adicionales.
- Descartar duplicados usando nodo, sesión y secuencia.
- Exponer contadores de éxito, reintentos y descartes.

**Criterio de cierre:** una pérdida de ACK provoca reintento sin duplicar la
muestra final.

### Hito WSN-3: descubrimiento de vecinos

- Emitir anuncios periódicos.
- Mantener una tabla acotada de vecinos.
- Registrar profundidad al sink, última recepción y estado activo.
- Expirar vecinos no escuchados dentro del tiempo configurado.

### Hito WSN-4: padre y retransmisión multisalto

- Elegir un vecino activo con menor profundidad.
- Evitar elegir vecinos con profundidad igual o mayor.
- Limitar el recorrido mediante TTL.
- Conservar identidad de origen, sesión y secuencia al reenviar.

### Hito WSN-5: recuperación e incorporación

- Apagar el padre actual y medir la convergencia a otro camino.
- Reiniciar nodos en distinto orden.
- Incorporar un nodo después de que la red ya esté activa.
- Confirmar que todas las muestras vuelven a llegar al sink.

Para cada hito registrar parámetros, topología, duración, cantidad de muestras y
resultado real. No declarar éxito únicamente por observar algunas líneas UART.

## 9. Pasarela serie-MQTT

La pasarela debe:

- leer una línea estructurada por muestra;
- validar tipos, rangos y versión;
- deduplicar por `(node_id, boot_id, seq)`;
- agregar una hora UTC de recepción sin presentarla como hora de adquisición;
- publicar con topics estables;
- auditar muestras inválidas, duplicadas, publicadas y descartadas;
- declarar qué ocurre durante una caída del broker.

### Lista de validación

- [ ] Probar una línea válida conocida.
- [ ] Rechazar JSON malformado.
- [ ] Rechazar valores fuera de rango.
- [ ] Rechazar una versión desconocida.
- [ ] Detectar una segunda copia de la misma muestra.
- [ ] Verificar reconexión a Mosquitto.
- [ ] Comparar muestras UART contra mensajes MQTT.

## 10. Mosquitto y Home Assistant

### Mosquitto

- Utilizar autenticación.
- No versionar contraseñas.
- Registrar topics, QoS, retención y disponibilidad.
- Probar publicación y suscripción antes de conectar hardware.

### Home Assistant

- Crear un dispositivo por aula.
- Separar medición e inferencia de ocupación.
- Mostrar temperatura, humedad, luz, batería, antigüedad y disponibilidad.
- Tratar datos vencidos como desconocidos, no como aula libre.
- Implementar umbral, histéresis y tiempo de permanencia por aula.
- No accionar alarmas con entidades no disponibles.

## 11. Nodo ESPHome

La rama Wi-Fi utilizará un Arduino Nano ESP32 y se integrará directamente
mediante la API nativa de ESPHome, sin pasar por Mosquitto. El cambio respecto
del ESP8266 citado en el enunciado se documenta como sustitución de plataforma;
la función exigida y el mecanismo de integración permanecen iguales.

| Decisión | Estado |
|---|---|
| Arduino Nano ESP32 | Seleccionado |
| ESP8266 citado en el enunciado | No se implementará |
| Sensor y pin definitivo | Pendiente de validación física |

## 12. Ensayos y análisis

Cada ensayo debe definir antes de ejecutarse:

- pregunta o hipótesis;
- topología y plano;
- canal, potencia y temporizadores;
- nodos encendidos;
- duración y período de muestreo;
- cantidad esperada de muestras;
- criterio de éxito;
- archivos que conservarán los datos crudos.

Métricas mínimas:

- PDR de muestras únicas recibidas sobre muestras generadas;
- reintentos por salto;
- duplicados;
- cambios de padre;
- tiempo de recuperación;
- antigüedad de los datos;
- disponibilidad de cada nodo.

## 13. Evidencias, imágenes y videos

### 13.1 Imágenes

Guardar los originales en `evidencias/imagenes/` y registrar cada imagen:

| ID | Archivo | Qué demuestra | Fecha | Uso previsto |
|---|---|---|---|---|
| IMG-001 | [`2026-12-05_h00_TB-01_foto_identidad_01.jpeg`](../evidencias/imagenes/2026-12-05_h00_TB-01_foto_identidad_01.jpeg) | Placa TelosB conectada por USB con etiqueta `TB-01` legible | 2026-12-05 | Manual/informe/presentación |
| IMG-002 | [`2026-12-05_h00_TB-02_foto_identidad_01.jpeg`](../evidencias/imagenes/2026-12-05_h00_TB-02_foto_identidad_01.jpeg) | Placa TelosB conectada por USB con etiqueta `TB-02` legible | 2026-12-05 | Manual/informe/presentación |
| IMG-003 | [`2026-12-05_h00_TB-03_foto_identidad_01.jpeg`](../evidencias/imagenes/2026-12-05_h00_TB-03_foto_identidad_01.jpeg) | Placa TelosB conectada por USB con etiqueta `TB-03` legible | 2026-12-05 | Manual/informe/presentación |
| IMG-004 | [`2026-12-05_h00_TB-04_foto_identidad_01.jpeg`](../evidencias/imagenes/2026-12-05_h00_TB-04_foto_identidad_01.jpeg) | Placa TelosB conectada por USB con etiqueta `TB-04` legible | 2026-12-05 | Manual/informe/presentación |

Para insertar una imagen en Markdown:

```markdown
![Descripción verificable](../evidencias/imagenes/archivo.png)
```

La descripción debe explicar qué se observa, no afirmar una causa que la imagen
por sí sola no demuestre.

### 13.2 Videos

Los videos pueden alojarse externamente. El repositorio conserva enlace,
descripción y fecha:

| ID | Demostración | Enlace | Fecha | Estado |
|---|---|---|---|---|
| VID-001 | TB-01: patrón LED de identificación | [YouTube](https://youtu.be/QrYDzKOOjjw) | 2026-12-05 | Enlace incorporado; patrón aprobado por observación directa |
| VID-006 | TB-02: patrón LED de dos pulsos | [YouTube](https://youtu.be/TVPIYxqgpro) | 2026-12-05 | Enlace incorporado; patrón aprobado por observación directa |
| VID-007 | TB-03: patrón LED de tres pulsos | [YouTube](https://youtu.be/rHKKi0v0sQE) | 2026-12-05 | Enlace incorporado; patrón aprobado por observación directa |
| VID-008 | TB-04: patrón LED de cuatro pulsos | [YouTube](https://youtu.be/eLATRumysII) | 2026-12-05 | Enlace incorporado; patrón aprobado por observación directa |
| VID-002 | Ruta multisalto | Pendiente | Pendiente | Pendiente |
| VID-003 | Recuperación de ruta | Pendiente | Pendiente | Pendiente |
| VID-004 | Integración completa | Pendiente | Pendiente | Pendiente |

Antes de publicar, comprobar que el enlace abre sin permisos personales y que el
video no expone credenciales, tokens, redes Wi-Fi o información sensible.

## 14. Resolución de problemas

Agregar una entrada sólo después de verificar la causa y la solución:

### Plantilla de incidencia

**Síntoma:** pendiente  
**Entorno y versión:** pendiente  
**Causa comprobada:** pendiente  
**Diagnóstico utilizado:** pendiente  
**Solución:** pendiente  
**Cómo se verificó:** pendiente  
**Evidencia:** pendiente

## 15. Registro de decisiones

| ID | Fecha | Decisión | Motivo | Alternativas | Evidencia/autoridad |
|---|---|---|---|---|---|
| DEC-001 | 2026-12-04 | Usar 3 TelosB de aula y 1 sink | Coincide con el alcance y el hardware disponible | Agregar relay dedicado, no viable con 4 placas | Enunciado e inventario |
| DEC-002 | 2026-12-05 | Usar Arduino Nano ESP32 con ESPHome | Hardware disponible y decisión explícita del proyecto; conserva API nativa ESPHome | ESP8266 | Definición del responsable del TPF |

## 16. Bitácora de cambios

| Fecha | Cambio | Responsable | Validación |
|---|---|---|---|
| 2026-12-04 | Creación de la estructura inicial del manual | Aldo Pastore | Borrador |
| 2026-12-05 | Verificación individual completa de TB-01 e incorporación de foto y video | Aldo Pastore | Validada |
| 2026-12-05 | Verificación individual completa de TB-02 e incorporación de foto y video | Aldo Pastore | Validada |
| 2026-12-05 | Verificación individual completa de TB-03 e incorporación de foto y video | Aldo Pastore | Validada |
| 2026-12-06 | Verificación individual completa de TB-04 e incorporación de foto y video | Aldo Pastore | Validada |

