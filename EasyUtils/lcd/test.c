#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "u_lcd.h"

#define TEST_WIDTH 16
#define TEST_HEIGHT 16

static uint32_t g_pixels[TEST_HEIGHT][TEST_WIDTH];
static unsigned int g_out_of_bounds_writes;
static unsigned int g_failures;

static void write_pixel(uint16_t x, uint16_t y, uint32_t color, void *user_data)
{
    (void)user_data;

    if (x >= TEST_WIDTH || y >= TEST_HEIGHT) {
        g_out_of_bounds_writes++;
        return;
    }

    g_pixels[y][x] = color;
}

static void write_block(uint16_t x, uint16_t y, uint16_t width,
                        uint16_t height, uint32_t color, void *user_data)
{
    uint32_t row;
    uint32_t column;

    (void)user_data;

    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            uint32_t pixel_x = (uint32_t)x + column;
            uint32_t pixel_y = (uint32_t)y + row;

            if (pixel_x >= TEST_WIDTH || pixel_y >= TEST_HEIGHT) {
                g_out_of_bounds_writes++;
            } else {
                g_pixels[pixel_y][pixel_x] = color;
            }
        }
    }
}

static unsigned int count_pixels(void)
{
    unsigned int count = 0;
    uint16_t x;
    uint16_t y;

    for (y = 0; y < TEST_HEIGHT; y++) {
        for (x = 0; x < TEST_WIDTH; x++) {
            if (g_pixels[y][x] != 0) {
                count++;
            }
        }
    }

    return count;
}

static void check(int passed, const char *name)
{
    printf("[%s] %s\n", passed ? "PASS" : "FAIL", name);
    if (!passed) {
        g_failures++;
    }
}

int main(void)
{
    struct u_lcd lcd = {
        TEST_WIDTH,
        TEST_HEIGHT,
        0,
        write_pixel,
        write_block
    };

    u_lcd_set_color(&lcd, 0x00FFFFFFu);
    u_lcd_draw_line(&lcd, 2, 1, 6, 1);
    check(count_pixels() == 5 && g_pixels[1][2] == lcd.color &&
          g_pixels[1][6] == lcd.color, "draw horizontal line");

    memset(g_pixels, 0, sizeof(g_pixels));
    u_lcd_draw_rectangle(&lcd, 2, 2, 3, 2);
    check(count_pixels() == 10 && g_pixels[2][2] == lcd.color &&
          g_pixels[4][5] == lcd.color && g_pixels[3][3] == 0,
          "draw rectangle outline");

    memset(g_pixels, 0, sizeof(g_pixels));
    u_lcd_fill_circle(&lcd, 8, 8, 2);
    check(g_pixels[8][8] == lcd.color && g_pixels[8][6] == lcd.color &&
          g_pixels[8][10] == lcd.color && g_pixels[8][5] == 0,
          "fill circle");

    memset(g_pixels, 0, sizeof(g_pixels));
    u_lcd_fill_ellipse(&lcd, 8, 8, 3, 2);
    check(g_pixels[8][8] == lcd.color && g_pixels[8][5] == lcd.color &&
          g_pixels[8][11] == lcd.color && g_pixels[8][12] == 0,
          "fill ellipse");

    u_lcd_clear(&lcd);
    check(count_pixels() == TEST_WIDTH * TEST_HEIGHT &&
          g_pixels[0][0] == lcd.color &&
          g_pixels[TEST_HEIGHT - 1][TEST_WIDTH - 1] == lcd.color,
          "clear display");
    check(g_out_of_bounds_writes == 0, "all test writes stay in display bounds");

    if (g_failures == 0) {
        puts("lcd tests passed");
        return 0;
    }

    printf("lcd tests failed: %u check(s)\n", g_failures);
    return 1;
}
