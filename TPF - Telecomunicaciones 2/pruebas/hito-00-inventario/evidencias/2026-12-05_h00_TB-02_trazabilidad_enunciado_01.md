# TB-02 - Trazabilidad frente al enunciado

Este registro delimita qué requisitos del Trabajo Práctico Final se verifican en
el Hito 0 y cuáles deben comprobarse en etapas posteriores. Evita interpretar la
prueba de diagnóstico como una validación completa del nodo WSN.

| Requisito del enunciado | Estado para TB-02 | Evidencia o etapa prevista |
|---|---|---|
| Identificador único | VERIFICADO: `TB-02`, `NODE_ID=2` | Detección, flash y UART |
| Asociación estable nodo-aula | DEFINIDA LÓGICAMENTE: `aula_01` | Aula física definitiva y plano pendientes |
| RIOT y compilador registrados | VERIFICADO | RIOT `2026.04@835e7a8b85f3`; GCC `9.3.1.11` |
| Uso de memoria | VERIFICADO | Flash 17118 bytes; RAM estática 2414 bytes |
| Grabación y salida serie | VERIFICADO | GoodFET y UART a 9600 bit/s |
| Reinicio reproducible | VERIFICADO | Dos reinicios con identidad estable |
| Patrón LED de identidad | VERIFICADO: dos pulsos, pausa y repetición | Acta `E00-02-LED-OBS` |
| Fotografía y video | VERIFICADO: evidencia incorporada | `E00-02-FOTO` y `E00-02-LED` |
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

## Criterio de aprobación individual

La verificación funcional de TB-02 en el Hito 0 está aprobada y significa que la
placa está apta para continuar con sensores y radio. La evidencia audiovisual
del diagnóstico individual está incorporada. La aprobación no significa que
TB-02 ya funciona como nodo WSN completo ni que cumple por sí sola las etapas de
enrutamiento e integración.
