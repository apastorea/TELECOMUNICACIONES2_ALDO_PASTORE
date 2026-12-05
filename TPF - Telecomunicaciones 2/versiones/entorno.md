# Versiones del entorno

Completar únicamente con versiones comprobadas en el equipo de trabajo.

| Componente | Versión/revisión | Método de instalación | Fecha verificada |
|---|---|---|---|
| RIOT | 2026.04, commit `835e7a8b85` | `/home/aldop/RIOT` en WSL | 2026-12-04 |
| Toolchain MSP430 | `msp430-elf-gcc 9.3.1.11` | `/opt/msp430-gcc/bin` | 2026-12-04 |
| Docker | Pendiente | Pendiente | Pendiente |
| Docker Compose | Pendiente | Pendiente | Pendiente |
| Mosquitto | Pendiente | Pendiente | Pendiente |
| Home Assistant | Pendiente | Pendiente | Pendiente |
| ESPHome | Pendiente | Pendiente | Pendiente |
| GNU Make | 4.4.1 | Ubuntu/WSL | 2026-12-04 |
| Sistema de compilación | Ubuntu 26.04 LTS, WSL 2 | Windows | 2026-12-04 |
| Python | Pendiente | Pendiente | Pendiente |

## Observaciones

- El toolchain MSP430 existe, pero `/opt/msp430-gcc/bin` no forma parte del
  `PATH` por defecto. Los comandos de compilación lo agregan explícitamente.
- El árbol RIOT contiene cambios previos del usuario. El TPF no los elimina ni
  los sobrescribe; el firmware se mantiene fuera de ese árbol.

