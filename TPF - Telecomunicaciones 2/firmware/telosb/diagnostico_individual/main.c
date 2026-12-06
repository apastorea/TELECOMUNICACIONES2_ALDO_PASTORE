#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "board.h"
#include "shell.h"
#include "ztimer.h"
#include "ztimer/periodic.h"

#if (NODE_ID < 1) || (NODE_ID > 4)
#error "NODE_ID debe estar entre 1 y 4"
#endif

#define PATTERN_TICK_MS   (200U)
#define PATTERN_GAP_TICKS (5U)

static ztimer_periodic_t pattern_timer;
static volatile bool id_pattern_enabled = true;
static volatile uint8_t pattern_tick;

static void leds_off(void)
{
    LED0_OFF;
    LED1_OFF;
    LED2_OFF;
}
static void print_identity(void)
{
    puts("TPF TelosB - diagnostico individual");
    printf("NODE_ID=%u\n", (unsigned)NODE_ID);
    puts("BOARD=telosb");
    puts("MCU=MSP430F1611");
    puts("UART_BAUD=19200");
    printf("LED_PATTERN=%u pulsos en LED0\n", (unsigned)NODE_ID);
}

static bool pattern_timer_cb(void *arg)
{
    (void)arg;

    if (!id_pattern_enabled) {
        return ZTIMER_PERIODIC_KEEP_GOING;
    }

    const uint8_t pulse_ticks = (uint8_t)(2U * NODE_ID);

    LED1_OFF;
    LED2_OFF;

    if (pattern_tick < pulse_ticks) {
        if ((pattern_tick % 2U) == 0U) {
            LED0_ON;
        }
        else {
            LED0_OFF;
        }
    }
    else {
        LED0_OFF;
    }

    pattern_tick++;
    if (pattern_tick >= (uint8_t)(pulse_ticks + PATTERN_GAP_TICKS)) {
        pattern_tick = 0U;
    }

    return ZTIMER_PERIODIC_KEEP_GOING;
}

static void enable_id_pattern(void)
{
    leds_off();
    pattern_tick = 0U;
    id_pattern_enabled = true;
}

static void set_manual_leds(bool led0, bool led1, bool led2)
{
    id_pattern_enabled = false;
    leds_off();

    if (led0) {
        LED0_ON;
    }
    if (led1) {
        LED1_ON;
    }
    if (led2) {
        LED2_ON;
    }
}

static int cmd_id(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    print_identity();
    return 0;
}

static int cmd_uptime(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    const uint32_t uptime_ms = ztimer_now(ZTIMER_MSEC);
    printf("UPTIME_MS=%" PRIu32 "\n", uptime_ms);
    return 0;
}

static int cmd_version(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    puts(RIOT_VERSION);
    return 0;
}

static int cmd_leds(int argc, char **argv)
{
    if (argc != 2) {
        puts("Uso: leds id|off|0|1|2|all");
        return 1;
    }

    if (strcmp(argv[1], "id") == 0) {
        enable_id_pattern();
        puts("LEDS=ID_PATTERN");
    }
    else if (strcmp(argv[1], "off") == 0) {
        set_manual_leds(false, false, false);
        puts("LEDS=OFF");
    }
    else if (strcmp(argv[1], "0") == 0) {
        set_manual_leds(true, false, false);
        puts("LEDS=LED0");
    }
    else if (strcmp(argv[1], "1") == 0) {
        set_manual_leds(false, true, false);
        puts("LEDS=LED1");
    }
    else if (strcmp(argv[1], "2") == 0) {
        set_manual_leds(false, false, true);
        puts("LEDS=LED2");
    }
    else if (strcmp(argv[1], "all") == 0) {
        set_manual_leds(true, true, true);
        puts("LEDS=ALL");
    }
    else {
        puts("Valor invalido. Uso: leds id|off|0|1|2|all");
        return 1;
    }

    return 0;
}

static const shell_command_t commands[] = {
    { "id", "Muestra la identidad y configuracion de la placa", cmd_id },
    { "uptime", "Muestra el tiempo activo en milisegundos", cmd_uptime },
    { "leds", "Controla LEDs o reactiva el patron de identidad", cmd_leds },
    { "version", "Muestra la version de RIOT", cmd_version },
    { NULL, NULL, NULL }
};

int main(void)
{
    char line_buf[SHELL_DEFAULT_BUFSIZE];

    leds_off();
    print_identity();
    puts("Comandos: help, id, uptime, leds, version");

    ztimer_periodic_init(ZTIMER_MSEC,
                         &pattern_timer,
                         pattern_timer_cb,
                         NULL,
                         PATTERN_TICK_MS);
    ztimer_periodic_start(&pattern_timer);

    shell_run(commands, line_buf, sizeof(line_buf));
    return 0;
}
