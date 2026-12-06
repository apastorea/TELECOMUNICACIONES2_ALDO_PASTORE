# TB-03 - Trazabilidad frente al enunciado

Este registro delimita qué requisitos del Trabajo Práctico Final se verifican en
el Hito 0 y cuáles deben comprobarse en etapas posteriores. Evita interpretar la
prueba de diagnóstico como una validación completa del nodo WSN.

| Requisito del enunciado | Estado para TB-03 | Evidencia o etapa prevista |
|---|---|---|
| Identificador único | VERIFICADO: `TB-03`, `NODE_ID=3` | Detección, flash y UART |
| Asociación estable nodo-aula | DEFINIDA LÓGICAMENTE: `aula_02` | Aula física definitiva y plano pendientes |
| RIOT y compilador registrados | VERIFICADO | RIOT `2026.04@835e7a8b85f3`; GCC `9.3.1.11` |
| Uso de memoria | VERIFICADO | Flash 17122 bytes; RAM estática 2414 bytes |
| Grabación y salida serie | VERIFICADO | GoodFET y UART a 9600 bit/s |
| Reinicio reproducible | VERIFICADO | Dos reinicios con identidad estable |
| Patrón LED de identidad | VERIFICADO: tres pulsos, pausa y repetición | Acta `E00-03-LED-OBS` |
| Fotografía y video | PENDIENTE | Obtener foto con etiqueta `TB-03` y video deseable |
| Sensores de luz, temperatura, humedad y batería | DIFERIDO | Hito de sensores; no usados por el diagnóstico |
| Controladores y unidades de sensores | DIFERIDO | Verificar hardware presente y conversiones válidas |
| Radio IEEE 802.15.4, canal y potencia | DIFERIDO | Hito de enlace; no usados por el diagnóstico |
| Descubrimiento de vecinos y tabla acotada | DIFERIDO | Desarrollo WSN |
| Padre, saltos, ACK, dos reintentos, deduplicación y TTL | DIFERIDO | Desarrollo WSN |
| Reenvío multisalto y recuperación de ruta | DIFERIDO | Ensayos WSN con cuatro TelosB |
| Ubicación, plano y criterio de enlace utilizable | DIFERIDO | Selección y medición en las tres aulas |
| Muestreo de 10 s y posterior período de 1 min | DIFERIDO | Firmware de adquisición |
| Trama definitiva con sesión, secuencia, mediciones y padre | DIFERIDO | Firmware WSN |
| Pasarela serie-MQTT y Home Assistant | FUERA DEL HITO 0 | Etapas de integración |

## Estado individual

TB-03 superó detección, compilación, grabación, UART, comandos, dos reinicios y
la observación directa del patrón LED. La verificación funcional individual del
Hito 0 está **APROBADA**; la fotografía y el video demostrativo permanecen
pendientes de incorporación. Sensores, radio y WSN siguen diferidos a sus hitos
específicos.
