/* Transmitter: a line typed on the PC goes out as a frame, three times.
 *
 *   Hello       sent as a text frame
 *   /door 90    sent as a command frame
 *
 * Lines that start with # are test commands and are not sent:
 *   #0     repeat 0x00 (10 kHz on PA0)     #5     repeat 0x55 (5 kHz)
 *   #stop  stop repeating                  #crc   CRC unit test vector
 *
 * LD2 blinks every 500 ms, or every 100 ms if the clock failed.
 */
#include <string.h>

#include "board.h"
#include "crc32.h"
#include "frame.h"
#include "lifi_protocol.h"
#include "manchester.h"
#include "uart2.h"

static volatile uint32_t ms;
static uint32_t blink_ms = 500u;

void SysTick_Handler(void)
{
    if (++ms % blink_ms == 0u) LED_TOGGLE();
}

static void delay_ms(uint32_t t)
{
    uint32_t start = ms;
    while (ms - start <= t) { }                  /* at least t */
}

static void send_message(uint8_t type, const char *data, uint32_t len)
{
    static uint8_t seq;
    uint8_t  frame[LIFI_MAX_FRAME];
    uint32_t n, i;

    manchester_stop();                           /* in case a test signal is on */
    n = frame_build(frame, type, seq, (const uint8_t *)data, len);
    for (i = 0u; i < LIFI_REPEATS; i++) {
        (void)manchester_send(frame, n);
        while (manchester_busy()) { }
        delay_ms(LIFI_GAP_MS);
    }
    uart2_puts("sent seq ");
    uart2_putu(seq);
    uart2_puts(", ");
    uart2_putu(len);
    uart2_puts(" bytes\r\n");
    seq++;
}

/* D3 91 01 00 + 00..1F -> 0x02EE681B (worked out separately on a PC) */
static void crc_test(void)
{
    uint8_t  v[36] = { 0xD3u, 0x91u, 0x01u, 0x00u };
    uint32_t i, crc;

    for (i = 0u; i < 32u; i++) v[4u + i] = (uint8_t)i;
    crc = crc32_calc(v, sizeof v);
    uart2_puts("CRC = 0x");
    uart2_puthex32(crc);
    uart2_puts(crc == 0x02EE681Bu ? " PASS\r\n" : " FAIL\r\n");
}

static void handle_line(const char *line, uint32_t len)
{
    if (line[0] == '#') {
        if      (!strcmp(line, "#0"))    { manchester_repeat(0x00u); uart2_puts("repeating 0x00\r\n"); }
        else if (!strcmp(line, "#5"))    { manchester_repeat(0x55u); uart2_puts("repeating 0x55\r\n"); }
        else if (!strcmp(line, "#stop")) { manchester_stop();        uart2_puts("stopped\r\n"); }
        else if (!strcmp(line, "#crc"))  { crc_test(); }
        else                             { uart2_puts("unknown test command\r\n"); }
        return;
    }
    send_message(line[0] == '/' ? LIFI_TYPE_COMMAND : LIFI_TYPE_TEXT, line, len);
}

int main(void)
{
    char     line[LIFI_MAX_DATA + 1u];
    uint32_t len = 0u, too_long = 0u;
    uint8_t  c;

    board_init();
    if (SystemCoreClock != SYSCLK_HZ) blink_ms = 100u;

    SysTick_Config(SYSCLK_HZ / 1000u);
    NVIC_SetPriority(SysTick_IRQn, 15);
    uart2_init(board_pclk1(), 115200u);
    manchester_init();

    uart2_puts("\r\nLi-Fi " BOARD_NAME ", SYSCLK = ");
    uart2_putu(SystemCoreClock);
    uart2_puts(SystemCoreClock == SYSCLK_HZ ? " Hz OK\r\n" : " Hz WRONG\r\n");
    uart2_puts("Type a message (max 32 characters) and press Enter\r\n");

    while (1) {
        if (!uart2_getc(&c)) continue;

        if (c == '\r' || c == '\n') {
            if (len == 0u) continue;             /* empty line, or the \n of \r\n */
            uart2_puts("\r\n");
            line[len] = '\0';
            if (too_long) uart2_puts("too long, not sent (max 32)\r\n");
            else          handle_line(line, len);
            len = 0u;
            too_long = 0u;
        } else if (c == 0x08u || c == 0x7Fu) {   /* backspace */
            if (len != 0u && !too_long) { len--; uart2_puts("\b \b"); }
        } else if (c >= 0x20u && c < 0x7Fu) {    /* printable ASCII only */
            if (len < LIFI_MAX_DATA) { line[len++] = (char)c; uart2_putc(c); }
            else                     { too_long = 1u; }
        }
    }
}
