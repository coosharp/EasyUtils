#include <stdint.h>
#include <stdio.h>

#include "u_fifo.h"

static unsigned int failures;

static void check(bool passed, const char *name)
{
    printf("[%s] %s\n", passed ? "PASS" : "FAIL", name);
    if (!passed) {
        failures++;
    }
}

int main(void)
{
    struct u_fifo fifo;
    uint8_t buffer[4];
    const uint8_t first[] = {1, 2, 3};
    const uint8_t wrapped[] = {4, 5, 6};
    uint8_t result[4];

    check(u_fifo_init(&fifo, buffer, 4, sizeof(buffer[0])), "initialize FIFO");
    check(u_fifo_is_empty(&fifo) && u_fifo_get_unused(&fifo) == 4,
          "initial FIFO state");
    check(u_fifo_push(&fifo, first, 3) == 3, "push values");
    check(u_fifo_poke(&fifo, (uint8_t[]){9}, 1, 1) == 1 &&
          u_fifo_peek(&fifo, result, 3, 0) == 3 &&
          result[0] == 1 && result[1] == 9 && result[2] == 3,
          "peek and poke");
    check(u_fifo_pop(&fifo, result, 2) == 2 &&
          result[0] == 1 && result[1] == 9,
          "pop values");
    check(u_fifo_push(&fifo, wrapped, 3) == 3 && u_fifo_is_full(&fifo),
          "wrap and fill FIFO");
    check(u_fifo_push(&fifo, first, 1) == 0, "reject push when full");
    check(u_fifo_pop(&fifo, result, 4) == 4 &&
          result[0] == 3 && result[1] == 4 &&
          result[2] == 5 && result[3] == 6 &&
          u_fifo_is_empty(&fifo),
          "pop wrapped values in order");
    u_fifo_reset(&fifo);
    check(u_fifo_get_unused(&fifo) == 4, "reset FIFO");

    {
        uint16_t element_buffer[2];
        const uint16_t values[] = {100, 200};
        uint16_t elements[2];

        check(u_fifo_init(&fifo, element_buffer, 2, sizeof(element_buffer[0])) &&
              u_fifo_push(&fifo, values, 2) == 2 &&
              u_fifo_pop(&fifo, elements, 2) == 2 &&
              elements[0] == 100 && elements[1] == 200,
              "read and write multi-byte elements");
    }

    if (failures == 0) {
        puts("fifo tests passed");
        return 0;
    }

    printf("fifo tests failed: %u check(s)\n", failures);
    return 1;
}
