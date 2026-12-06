# Redes inalámbricas de sensores e IoT

## Trabajo práctico final de Telecomunicaciones 2

**Autor:** Aldo Pastore  
**Institución:** Universidad Católica «Nuestra Señora de la Asunción»  
**Carrera:** Ingeniería Electrónica  
**Asignatura:** Telecomunicaciones 2  
**Docente:** Pendiente de completar  
**Fecha de entrega:** Pendiente de completar  
**Estado:** Borrador evolutivo; Hito 0 completo e integración WSN pendiente

---

## Resumen

Este trabajo propone el diseño, la implementación y la evaluación de una red
inalámbrica de sensores con cuatro plataformas TelosB y RIOT. Tres nodos se
destinan a aulas y el cuarto funciona como *sink*. La red debe recolectar
mediciones ambientales mediante rutas construidas automáticamente, incluyendo
al menos una ruta multisalto, y entregar los datos a Home Assistant a través de
una pasarela serie-MQTT y Mosquitto. Un nodo Wi-Fi complementario se integra por
la API nativa de ESPHome. Este documento se completará con la implementación,
los resultados originales y las limitaciones observadas; no se anticipan
conclusiones antes de ejecutar los ensayos.

**Palabras clave:** WSN, IoT, TelosB, RIOT, IEEE 802.15.4, MQTT, ESPHome, Home
Assistant.

## Índice

1. [Introducción](#1-introducción)
2. [Objetivos](#2-objetivos)
3. [Requisitos y alcance](#3-requisitos-y-alcance)
4. [Antecedentes y fundamentos](#4-antecedentes-y-fundamentos)
5. [Arquitectura del sistema](#5-arquitectura-del-sistema)
6. [Diseño del protocolo WSN](#6-diseño-del-protocolo-wsn)
7. [Implementación](#7-implementación)
8. [Metodología experimental](#8-metodología-experimental)
9. [Resultados](#9-resultados)
10. [Discusión](#10-discusión)
11. [Limitaciones](#11-limitaciones)
12. [Conclusiones y trabajo futuro](#12-conclusiones-y-trabajo-futuro)
13. [Referencias](#13-referencias)
14. [Anexos y material reproducible](#14-anexos-y-material-reproducible)

## 1. Introducción

Las redes inalámbricas de sensores permiten recolectar información distribuida
con nodos de recursos limitados. Además de transmitir una medición, una red de
este tipo debe responder a pérdidas, cambios de topología y reinicios sin
depender de rutas configuradas manualmente. El presente proyecto estudia estos
problemas mediante TelosB, RIOT e IEEE 802.15.4, y conecta la WSN con servicios
IoT de uso habitual.

El desafío central consiste en transportar las muestras de tres aulas hacia un
único *sink* mediante rutas seleccionadas automáticamente. El sistema debe
preservar la identidad de cada muestra, evitar duplicados y recuperarse ante la
caída de un camino. La capa de aplicación completa el recorrido desde la UART
del *sink* hasta Mosquitto y Home Assistant.

## 2. Objetivos

### 2.1 Objetivo general

Diseñar, implementar y evaluar una WSN con nodos TelosB y RIOT para monitorear
tres aulas, integrando sus mediciones con Mosquitto y Home Assistant, y añadir
un nodo Wi-Fi complementario mediante ESPHome.

### 2.2 Objetivos específicos

1. Implementar descubrimiento de vecinos, elección de padre, reenvío y
   recuperación de rutas hacia un *sink*.
2. Medir luz, temperatura, humedad relativa y nivel de batería en cada nodo de
   aula, según las capacidades verificadas del hardware.
3. Implementar confirmaciones de aplicación, reintentos acotados y detección de
   duplicados.
4. Construir una pasarela reproducible entre la salida serie del *sink* y MQTT.
5. Visualizar disponibilidad, antigüedad y variables por aula en Home Assistant.
6. Inferir posible ocupación a partir de luz, declarando sus limitaciones.
7. Evaluar entrega, recuperación y comportamiento de la red mediante ensayos
   documentados.

## 3. Requisitos y alcance

### 3.1 Hardware disponible

Se dispone de cuatro TelosB. Se asignarán tres a las aulas y uno al rol de
*sink*. Los nodos de aula también actuarán como repetidores, por lo que no se
reserva una placa exclusivamente para retransmisión.

El nodo Wi-Fi será un Arduino Nano ESP32 con ESPHome. Esta es una sustitución
explícita del ESP8266 citado en el enunciado; se conserva sin cambios su función
de nodo complementario y su integración directa con Home Assistant mediante la
API nativa de ESPHome. La sustitución de plataforma se documenta para que la
implementación no oculte diferencias de hardware.

### 3.2 Alcance funcional

| Componente | Función | Estado actual |
|---|---|---|
| WSN TelosB/RIOT | Sensado y recolección multisalto | Pendiente de implementación final |
| Sink | Recepción y salida serie estructurada | Pendiente |
| Pasarela | Validación, deduplicación y MQTT | Base de referencia disponible; integración pendiente |
| Mosquitto | Broker local | Configuración pendiente de validación |
| Home Assistant | Panel, inferencia y alarma | Pendiente |
| ESPHome | Nodo Wi-Fi complementario | Placa pendiente de decisión |

## 4. Antecedentes y fundamentos

### 4.1 Trabajos previos

Los laboratorios anteriores proporcionan experiencia con RIOT, TelosB, enlaces
IEEE 802.15.4 y retransmisión multisalto con ruta fija. Un proyecto previo de
domótica aporta experiencia con MQTT, Home Assistant, Docker y un nodo Wi-Fi.
Estos antecedentes se utilizan como guía técnica, pero no sustituyen las nuevas
funciones exigidas: rutas dinámicas, confirmaciones de aplicación, integración
reproducible y ensayos específicos.

### 4.2 IEEE 802.15.4 y TelosB

**Pendiente:** documentar hardware, transceptor, direccionamiento, tamaño de
trama y parámetros efectivamente utilizados, citando las fuentes técnicas.

### 4.3 RIOT

**Pendiente:** registrar revisión, módulos, controladores y restricciones de
memoria comprobadas durante la implementación.

### 4.4 Recolección multisalto

El protocolo se inspira conceptualmente en un árbol de recolección: cada nodo
elige un vecino con menor profundidad hacia el *sink*. No se pretende afirmar
compatibilidad completa con CTP. La métrica concreta, los temporizadores y el
procedimiento de convergencia se documentarán después de definirlos y ensayarlos.

### 4.5 MQTT, Mosquitto y Home Assistant

**Pendiente:** describir la arquitectura de publicación/suscripción, topics,
QoS, disponibilidad y tratamiento de datos vencidos según la configuración
final.

## 5. Arquitectura del sistema

```text
TelosB aula 1 ----\
TelosB aula 2 -----+-- IEEE 802.15.4 --> TelosB sink --> USB/UART
TelosB aula 3 ----/                                      |
                                                           v
                                               Pasarela serie-MQTT
                                                           |
                                                           v
                                                       Mosquitto
                                                           |
                                                           v
                                                    Home Assistant

Arduino Nano ESP32 -------- Wi-Fi / API ESPHome -----------^
```

### 5.1 Responsabilidades

- **Nodos de aula:** sensar, originar muestras, descubrir vecinos y reenviar.
- **Sink:** anunciar profundidad cero, recibir y emitir eventos estructurados.
- **Pasarela:** validar, deduplicar, agregar hora de recepción y publicar.
- **Mosquitto:** distribuir mensajes MQTT con autenticación.
- **Home Assistant:** presentar mediciones, disponibilidad e inferencias.
- **ESPHome:** aportar una medición Wi-Fi comparable mediante API nativa.

### 5.2 Plano y topología real

**Pendiente:** insertar el plano de las tres aulas, posiciones, distancias y
enlaces utilizables comprobados.

El plano se incorporará cuando se registren las posiciones y distancias reales;
por el momento no se presenta una figura provisional como evidencia.

## 6. Diseño del protocolo WSN

### 6.1 Tipos de mensajes

| Mensaje | Propósito | Campos definitivos |
|---|---|---|
| BEACON | Anunciar presencia y profundidad | Pendiente |
| BEACON_REPLY | Confirmar vecindad | Pendiente |
| DATA | Transportar una muestra | Pendiente |
| DATA_ACK | Confirmar recepción de aplicación | Pendiente |

### 6.2 Identidad, secuencia y duplicados

La identidad propuesta de una muestra es `(node_id, boot_id, seq)`. La versión
final debe especificar tamaños, reinicio de secuencia, orden de bytes y reglas
de comparación.

### 6.3 Tabla de vecinos

**Pendiente:** capacidad máxima, campos, política de reemplazo, período de
anuncio y tiempo de expiración.

### 6.4 Elección y cambio de padre

Un nodo sólo podrá seleccionar un vecino activo que anuncie menor profundidad.
La métrica de desempate y la reacción ante reintentos fallidos deben quedar
justificadas con recursos limitados y resultados experimentales.

### 6.5 ACK, reintentos y TTL

Se implementarán ACK de aplicación por salto, hasta dos reintentos adicionales
y un TTL para evitar circulación indefinida. **Pendiente:** describir la máquina
de estados y los temporizadores efectivos.

## 7. Implementación

### 7.1 Entorno y versiones

| Herramienta | Versión utilizada | Observaciones |
|---|---|---|
| RIOT | Pendiente | Pendiente |
| MSP430 toolchain | Pendiente | Pendiente |
| Docker | Pendiente | Pendiente |
| Mosquitto | Pendiente | Pendiente |
| Home Assistant | Pendiente | Pendiente |
| ESPHome | Pendiente | Pendiente |
| Python | Pendiente | Pendiente |

### 7.2 Firmware de nodos y sink

**Pendiente:** describir módulos, hilos, interrupciones, temporizadores, uso de
memoria y configuración por rol. Incluir fragmentos sólo cuando ayuden a
comprender una decisión; el código completo pertenece al repositorio.

### 7.3 Sensores y escalas

| Variable | Sensor/controlador real | Unidad o escala | Validación |
|---|---|---|---|
| Temperatura | Pendiente | °C | Pendiente |
| Humedad relativa | Pendiente | % | Pendiente |
| Luz | Pendiente | Cruda o lux documentado | Pendiente |
| Batería | Pendiente | mV o escala documentada | Pendiente |

No se denominará lux a una lectura sin conversión validada, ni se confundirá
flujo luminoso con iluminancia.

### 7.4 Salida serie y pasarela

**Pendiente:** insertar el esquema JSONL final, validaciones, clave de
deduplicación, política ante caída del broker y ejemplos capturados del sistema
real.

### 7.5 MQTT y Home Assistant

**Pendiente:** documentar topics, descubrimiento, entidades, panel, umbrales,
histéresis, permanencia y automatización de temperatura/ocupación.

### 7.6 ESPHome

**Pendiente:** completar después de la decisión de placa y de validar el sensor
físico. La integración deberá usar la API nativa.

## 8. Metodología experimental

### 8.1 Preguntas de evaluación

1. ¿Llegan al *sink* las muestras de los tres nodos en condiciones normales?
2. ¿Existe al menos una ruta real de dos o más saltos?
3. ¿La red cambia de padre después de perder el camino actual?
4. ¿Un nodo puede incorporarse o reiniciarse sin un orden de encendido fijo?
5. ¿La pasarela evita publicar duplicados?
6. ¿Home Assistant distingue datos disponibles, vencidos y desconocidos?

### 8.2 Variables y métricas

| Métrica | Definición | Fuente |
|---|---|---|
| PDR | Muestras únicas recibidas / muestras generadas | Contadores de nodo y sink |
| Reintentos | Intentos adicionales por salto | Contadores de firmware |
| Duplicados | Identidades repetidas | Sink y pasarela |
| Recuperación | Tiempo desde la pérdida hasta la nueva entrega | Logs sincronizados |
| Antigüedad | Hora actual menos hora de recepción | Home Assistant/pasarela |

### 8.3 Casos de prueba

| ID | Prueba | Configuración | Criterio de éxito | Estado |
|---|---|---|---|---|
| E01 | Enlace directo | 1 nodo + sink | Muestras decodificadas | Pendiente |
| E02 | Ruta multisalto | 2 nodos + sink | Origen llega con ≥2 saltos | Pendiente |
| E03 | Pérdida de ACK | Interferencia controlada | Reintento sin duplicado final | Pendiente |
| E04 | Caída de padre | Apagar padre actual | Recuperación por alternativa | Pendiente |
| E05 | Incorporación | Encender nodo tarde | Nodo converge y entrega | Pendiente |
| E06 | Cadena completa | 3 aulas + sink + servidor | Entidades coherentes | Pendiente |

## 9. Resultados

> Sección reservada para resultados originales. No completar con valores
> sintéticos salvo que se identifiquen explícitamente como pruebas de software y
> se mantengan separados de los ensayos físicos.

### 9.1 Verificación de hardware

La verificación individual se realiza antes de incorporar radio o sensores. La
campaña de verificación produjo los siguientes resultados:

| Placa | Identidad USB | Compilación | Grabación | UART y reinicios | Patrón LED | Evidencia física |
|---|---|---|---|---|---|---|
| TB-01 | FTDI `0403:6001`, serie `MFUD5VNF` | Aprobada | Aprobada, 17118 bytes | Aprobada, dos reinicios | Aprobado por observación directa | Foto incorporada y video enlazado |
| TB-02 | FTDI `0403:6001`, serie `MFUD5W25` | Aprobada | Aprobada, 17118 bytes | Aprobada, dos reinicios | Aprobado por observación directa | Foto incorporada y video enlazado |
| TB-03 | FTDI `0403:6001`, serie `MFUD5SIW` | Aprobada | Aprobada, 17122 bytes | Aprobada, dos reinicios | Aprobado por observación directa | Foto incorporada y video enlazado |
| TB-04 | FTDI `0403:6001`, serie `MFTFIXM8` | Aprobada | Aprobada, 16924 bytes | Aprobada a 19200 bit/s; dos arranques físicos | Aprobado por observación directa | Foto incorporada y video enlazado |

TB-01 informó `NODE_ID=1`, `MCU=MSP430F1611`, UART a 9600 bit/s y RIOT
2026.04. Respondió a los comandos de identidad, tiempo activo y control de LED,
y recuperó la misma identidad después de dos reinicios. Los registros originales
y sus huellas SHA-256 se conservan en
`pruebas/hito-00-inventario/evidencias/`. La fotografía `IMG-001` muestra la
placa conectada y la etiqueta `TB-01` legible; el video `VID-001` quedó enlazado
como respaldo del patrón. La prueba individual de TB-01 está aprobada.

TB-02 informó `NODE_ID=2` y el patrón de dos pulsos en LED0. Respondió a los
comandos de identidad, tiempo activo y control de LED, y conservó la identidad
después de dos reinicios. La fotografía `IMG-002` y el video `VID-006` quedaron
incorporados; la prueba individual está aprobada. Sensores, radio, canal,
potencia y funciones WSN no forman parte de este diagnóstico y permanecen
diferidos a sus hitos.

TB-03 fue identificada como FTDI `MFUD5SIW` en `COM6` y `/dev/ttyUSB0` antes de
la grabación. El firmware `NODE_ID=3` ocupó 17122 bytes de flash y 2414 bytes de
RAM estática. GoodFET programó y reinició la placa correctamente; la UART a
9600 bit/s respondió a identidad, tiempo activo, control de LED y versión, y
conservó la identidad después de dos reinicios. El primer `help` se mezcló con
bytes residuales y llegó como `he`; la repetición individual fue correcta y el
registro original conserva ambos hechos. La validación electrónica está
aprobada. El operador confirmó tres pulsos cortos, pausa y repetición, por lo que
la validación funcional individual está aprobada. La fotografía `IMG-003` y el
video `VID-007` quedaron incorporados.

![Placa TelosB conectada por USB con la etiqueta TB-03 legible](../evidencias/imagenes/2026-12-05_h00_TB-03_foto_identidad_01.jpeg)

TB-04 fue identificada como FTDI `0403:6001`, serie `MFTFIXM8`, y asociada al
enlace estable `/dev/serial/by-id/usb-FTDI_MTM-CM5000MSP_MFTFIXM8-if00-port0`.
El firmware `NODE_ID=4` ocupó 16924 bytes de flash y 2296 bytes de RAM estática.
GoodFET completó la grabación sin errores. La UART a 19200 bit/s respondió a
`help`, `id`, `uptime`, todas las variantes de `leds` y `version`; dos arranques
físicos conservaron la identidad. La fotografía `IMG-004` y el video `VID-008`
documentan la etiqueta y el patrón de cuatro pulsos. TB-04 está aprobada y el
Hito 0 queda cerrado para las cuatro placas.

![Placa TelosB conectada por USB con la etiqueta TB-04 legible](../evidencias/imagenes/2026-12-05_h00_TB-04_foto_identidad_01.jpeg)

![Placa TelosB conectada por USB con la etiqueta TB-02 legible](../evidencias/imagenes/2026-12-05_h00_TB-02_foto_identidad_01.jpeg)

![Placa TelosB conectada por USB con la etiqueta TB-01 legible](../evidencias/imagenes/2026-12-05_h00_TB-01_foto_identidad_01.jpeg)

### 9.2 Rendimiento de la WSN

| Ensayo | Generadas | Únicas en sink | PDR | Reintentos | Duplicados |
|---|---:|---:|---:|---:|---:|
| Pendiente | — | — | — | — | — |

### 9.3 Recuperación de ruta

**Pendiente:** incluir cronología, padre anterior, padre nuevo, pérdida durante
la transición y tiempo de recuperación.

### 9.4 Integración IoT

**Pendiente:** comparar UART, MQTT y entidades de Home Assistant para una misma
muestra identificada.

### 9.5 Monitoreo ambiental y ocupación

**Pendiente:** presentar series temporales, umbrales por aula y casos donde la
luz no representa correctamente la ocupación.

## 10. Discusión

La discusión se redactará después de obtener los resultados. Deberá distinguir:

- hechos observados;
- explicaciones respaldadas por evidencia;
- hipótesis no comprobadas;
- compromisos derivados de memoria, energía y topología;
- diferencias entre ACK MAC y ACK de aplicación;
- recepción en la pasarela y adquisición física de la muestra.

## 11. Limitaciones

Limitaciones conocidas antes de los ensayos:

- sólo se dispone de cuatro TelosB, sin unidad de reserva;
- la inferencia de ocupación basada en luz tiene falsos positivos y negativos;
- la placa Wi-Fi definitiva depende de confirmación docente;
- una hora agregada por la pasarela representa recepción, no necesariamente
  adquisición.

Se añadirán únicamente limitaciones comprobadas durante la implementación.

## 12. Conclusiones y trabajo futuro

**Pendiente de resultados.** Las conclusiones deberán responder a los objetivos
y citar métricas observadas. No se concluirá que la red es confiable basándose
solamente en una demostración breve.

## 13. Referencias

1. Enunciado del TPF de Telecomunicaciones 2, versión proporcionada por la
   cátedra.
2. Repositorio de laboratorios de Telecomunicaciones 2 de Aldo Pastore.
3. Repositorio del proyecto de domótica e IoT de Aldo Pastore.
4. Referencias técnicas de RIOT, ESPHome, Home Assistant y Mosquitto utilizadas
   durante la implementación. **Pendiente:** completar URLs, versiones y fechas
   de consulta.

## 14. Anexos y material reproducible

### A. Código y configuraciones

El repositorio incluirá firmware, pasarela, archivos Docker, Home Assistant y
ESPHome sin credenciales.

### B. Datos originales

Guardar originales en `datos/crudos/` y derivados reproducibles en
`datos/procesados/`, con un archivo de metadatos por ensayo.

### C. Inventario de imágenes

| ID | Archivo | Descripción | Sección |
|---|---|---|---|
| IMG-001 | `2026-12-05_h00_TB-01_foto_identidad_01.jpeg` | Placa TelosB conectada por USB y etiqueta `TB-01` legible | 9.1 |
| IMG-002 | `2026-12-05_h00_TB-02_foto_identidad_01.jpeg` | Placa TelosB conectada por USB y etiqueta `TB-02` legible | 9.1 |
| IMG-003 | `2026-12-05_h00_TB-03_foto_identidad_01.jpeg` | Placa TelosB conectada por USB y etiqueta `TB-03` legible | 9.1 |
| IMG-004 | `2026-12-05_h00_TB-04_foto_identidad_01.jpeg` | Placa TelosB conectada por USB y etiqueta `TB-04` legible | 9.1 |

### D. Videos demostrativos

| ID | Contenido | URL pública/compartible | Fecha |
|---|---|---|---|
| VID-001 | TB-01: patrón LED de identificación | [YouTube](https://youtu.be/QrYDzKOOjjw) | 2026-12-05 |
| VID-006 | TB-02: patrón LED de dos pulsos | [YouTube](https://youtu.be/TVPIYxqgpro) | 2026-12-05 |
| VID-007 | TB-03: patrón LED de tres pulsos | [YouTube](https://youtu.be/rHKKi0v0sQE) | 2026-12-05 |
| VID-008 | TB-04: patrón LED de cuatro pulsos | [YouTube](https://youtu.be/eLATRumysII) | 2026-12-05 |
| VID-002 | Ruta multisalto | Pendiente | Pendiente |
| VID-003 | Recuperación de ruta | Pendiente | Pendiente |
| VID-004 | Sistema completo | Pendiente | Pendiente |

