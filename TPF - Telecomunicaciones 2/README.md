# TPF - Telecomunicaciones 2

Repositorio de trabajo y entrega del proyecto **Redes inalámbricas de sensores e
IoT**. Esta carpeta comienza una implementación limpia. Los laboratorios y el
proyecto de domótica previos se utilizan como antecedentes técnicos, no como
resultado final del TPF.

## Objetivo

Implementar y evaluar una red con cuatro TelosB y RIOT:

- tres nodos de aula que miden luz, temperatura, humedad relativa y batería;
- un TelosB *sink* conectado por USB al servidor;
- rutas construidas automáticamente, con al menos un trayecto multisalto;
- pasarela serie-MQTT, Mosquitto y Home Assistant;
- un nodo Wi-Fi complementario integrado mediante la API nativa de ESPHome.

## Documentos vivos

- [Manual know how](manual/Manual_Know_How.md): procedimiento reproducible,
  decisiones, incidencias y bitácora.
- [Informe académico](informe/Informe_TPF.md): estructura de la memoria final y
  espacios reservados para resultados originales.
- [Guion de la presentación](documentacion/presentacion/Guion_Presentacion.md):
  recorrido visual tipo Prezi y evidencias que deberán incorporarse.
- [Registro de videos](evidencias/videos/README.md): enlaces a demostraciones.
- [Inventario de imágenes](evidencias/imagenes/README.md): capturas, fotografías
  y diagramas utilizados como evidencia.

## Por dónde empezar

1. Leer este README para conocer el alcance y el estado general.
2. Consultar el [Manual know how](manual/Manual_Know_How.md) para reproducir la
   instalación y los ensayos.
3. Revisar [Pruebas](pruebas/README.md) para acceder a los hitos y sus criterios
   de aprobación.
4. Abrir el [Hito 0](pruebas/hito-00-inventario/README.md) para ver el inventario
   y la verificación individual de los cuatro TelosB.
5. Usar el [Informe](informe/Informe_TPF.md) como documento académico principal.

## Estado

| Frente | Estado |
|---|---|
| Estructura de entrega | Iniciada |
| Manual know how | Borrador evolutivo |
| Informe | Borrador evolutivo |
| Presentación | Borrador visual creado |
| Verificación individual de los TelosB | Completa: 4 de 4 placas aprobadas |
| Firmware WSN final | Pendiente |
| Integración IoT | Pendiente |
| Ensayos y resultados | Pendiente |

Los valores experimentales permanecen vacíos hasta ejecutar pruebas reales y
conservar sus datos originales.

## Estructura

```text
firmware/           Código RIOT y ESPHome
gateway/            Pasarela serie-MQTT
infraestructura/    Docker, Mosquitto y Home Assistant
manual/             Manual know how en español
informe/            Informe académico y futuros entregables
documentacion/      Presentación y material auxiliar
evidencias/         Imágenes y enlaces de videos
datos/              Datos crudos y procesados
pruebas/            Planes, scripts y resultados de prueba
versiones/          Registro del entorno utilizado
```

Cada carpeta tiene un README frontal que explica su propósito, el contenido que
debe guardarse allí y los enlaces al siguiente nivel de detalle.

## Política de evidencias

1. Los datos crudos nunca se sobrescriben.
2. Una captura debe indicar qué demuestra y bajo qué configuración se obtuvo.
3. Los videos se publican mediante enlaces; no se suben archivos pesados al
   repositorio.
4. No se versionan contraseñas, tokens, redes Wi-Fi ni archivos internos de
   Home Assistant.
5. Una función se marca como validada únicamente después de repetirla y guardar
   evidencia.

