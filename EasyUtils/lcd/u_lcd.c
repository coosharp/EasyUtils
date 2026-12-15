/**
 * @file u_lcd.c
 *
 */
  
/*********************
 *      INCLUDES
 *********************/
#include "u_lcd.h"
/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/ 
void u_lcd_draw_line(const struct u_lcd * lcd, uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
        int dx = x1 - x0;
        int dy = y1 - y0;
        int adx = dx < 0 ? -dx : dx;
        int ady = dy < 0 ? -dy : dy;
        int sx = (dx >= 0) ? 1 : -1;
        int sy = (dy >= 0) ? 1 : -1;

        if (adx >= ady) {
                int err = adx >> 1;
                int y = y0;

                for (int x = x0; ; x += sx) {

                        u_lcd_draw_point(lcd, x, y);

                        if (x == x1) break;

                        err -= ady;
                        if (err < 0) {
                                y += sy;
                                err += adx;
                        }
                }
        } 
        else {
                int err = ady >> 1;
                int x = x0;

                for (int y = y0; ; y += sy) {

                        u_lcd_draw_point(lcd, x, y);

                        if (y == y1) break;

                        err -= adx;
                        if (err < 0) {
                                x += sx;
                                err += ady;
                        }
                }
        }
}

void u_lcd_draw_triangle(const struct u_lcd * lcd, uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
        u_lcd_draw_line(lcd, x0, y0, x1, y1);
        u_lcd_draw_line(lcd, x1, y1, x2, y2);
        u_lcd_draw_line(lcd, x2, y2, x0, y0);
}

void u_lcd_draw_rectangle(const struct u_lcd * lcd, uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
        uint16_t x0 = x;
        uint16_t y0 = y;
        uint16_t x1 = x + width;
        uint16_t y1 = y + height;

        u_lcd_draw_line(lcd, x0, y0, x1, y0); 
        u_lcd_draw_line(lcd, x0, y1, x1, y1); 
        u_lcd_draw_line(lcd, x0, y0, x0, y1); 
        u_lcd_draw_line(lcd, x1, y0, x1, y1); 
}

void u_lcd_draw_circle(const struct u_lcd * lcd, uint16_t x, uint16_t y, uint16_t radius)
{
        int32_t cx = x;
        int32_t cy = y;
        int32_t x_offset = 0;
        int32_t y_offset = radius;
        int32_t decision = 1 - (int32_t)radius;

        if (radius == 0) {
                u_lcd_draw_point(lcd, x, y);
                return;
        }

        while (x_offset <= y_offset) {
                u_lcd_draw_point(lcd, cx + x_offset, cy + y_offset);
                u_lcd_draw_point(lcd, cx - x_offset, cy + y_offset);
                u_lcd_draw_point(lcd, cx + x_offset, cy - y_offset);
                u_lcd_draw_point(lcd, cx - x_offset, cy - y_offset);

                u_lcd_draw_point(lcd, cx + y_offset, cy + x_offset);
                u_lcd_draw_point(lcd, cx - y_offset, cy + x_offset);
                u_lcd_draw_point(lcd, cx + y_offset, cy - x_offset);
                u_lcd_draw_point(lcd, cx - y_offset, cy - x_offset);

                if (decision < 0) {
                        decision += 2 * x_offset + 3;
                } else {
                        decision += 2 * (x_offset - y_offset) + 5;
                        y_offset--;
                }
                x_offset++;
        }
}

void u_lcd_draw_ellipse(const struct u_lcd * lcd, uint16_t x, uint16_t y, uint16_t a, uint16_t b)
{
        if (a == 0 && b == 0) { u_lcd_draw_point(lcd, x, y); return; }
        if (a == 0) {
                for (int y_offset = -(int)b; y_offset <= b; y_offset++)
                        u_lcd_draw_point(lcd, x, y + y_offset);
                return;
        }
        if (b == 0) {
                for (int x_offset = -(int)a; x_offset <= a; x_offset++)
                        u_lcd_draw_point(lcd, x + x_offset, y);
                return;
        }

        long long a2 = (long long)a * a;
        long long b2 = (long long)b * b;
        long long x_offset = -(long long)a, y_offset = 0;
        long long dx = (1 + 2 * x_offset) * b2;
        long long dy = x_offset * x_offset;
        long long err = dx + dy;
        long long e2;

        do {
                u_lcd_draw_point(lcd, (uint16_t)(x - x_offset), (uint16_t)(y + y_offset));
                u_lcd_draw_point(lcd, (uint16_t)(x + x_offset), (uint16_t)(y + y_offset));
                u_lcd_draw_point(lcd, (uint16_t)(x + x_offset), (uint16_t)(y - y_offset));
                u_lcd_draw_point(lcd, (uint16_t)(x - x_offset), (uint16_t)(y - y_offset));

                e2 = 2 * err;
                if (e2 >= dx) { x_offset++; err += dx += 2 * b2; }
                if (e2 <= dy) { y_offset++; err += dy += 2 * a2; }
        } while (x_offset <= 0);

        while (y_offset++ < b) {
                u_lcd_draw_point(lcd, x, (uint16_t)(y + y_offset));
                u_lcd_draw_point(lcd, x, (uint16_t)(y - y_offset));
        }
}

void u_lcd_fill_circle(const struct u_lcd *lcd, uint16_t x, uint16_t y, uint16_t radius)
{
        int x_offset = radius;
        int y_offset = 0;
        int err = 1 - radius;

        while (x_offset >= y_offset) {
                u_lcd_fill_rectangle(lcd, x - x_offset, y + y_offset, 2 * x_offset + 1, 1);
                if (y_offset != 0) {
                        u_lcd_fill_rectangle(lcd, x - x_offset, y - y_offset, 2 * x_offset + 1, 1);
                }
                if (x_offset != y_offset) {
                        u_lcd_fill_rectangle(lcd, x - y_offset, y + x_offset, 2 * y_offset + 1, 1);
                        u_lcd_fill_rectangle(lcd, x - y_offset, y - x_offset, 2 * y_offset + 1, 1);
                }

                y_offset++;
                if (err < 0) {
                        err += 2 * y_offset + 1;
                } 
                else {
                        x_offset--;
                        err += 2 * (y_offset - x_offset) + 1;
                }
        }
}

void u_lcd_fill_ellipse(const struct u_lcd *lcd, uint16_t x, uint16_t y, uint16_t a, uint16_t b)
{
        if (a < 1 || b < 1) return;

        int32_t x_offset, y_offset, s;
        int32_t rx2 = a * a;
        int32_t ry2 = b * b;
        int32_t fx2 = 4 * rx2;
        int32_t fy2 = 4 * ry2;

        for (x_offset = 0, y_offset = b, s = 2 * ry2 + rx2 * (1 - 2 * b);
                ry2 * x_offset <= rx2 * y_offset;
                x_offset++)
        {
                int w = 2 * x_offset + 1;
                u_lcd_fill_rectangle(lcd, (uint16_t)(x - x_offset), (uint16_t)(y - y_offset), (uint16_t)w, 1);
                u_lcd_fill_rectangle(lcd, (uint16_t)(x - x_offset), (uint16_t)(y + y_offset), (uint16_t)w, 1);

                if (s >= 0) {
                        s += fx2 * (1 - y_offset);
                        y_offset--;
                }
                s += ry2 * ((4 * x_offset) + 6);
        }

        for (x_offset = a, y_offset = 0, s = 2 * rx2 + ry2 * (1 - 2 * a);
                rx2 * y_offset <= ry2 * x_offset;
                y_offset++)
        {
                int w = 2 * x_offset + 1;
                u_lcd_fill_rectangle(lcd, (uint16_t)(x - x_offset), (uint16_t)(y - y_offset), (uint16_t)w, 1);
                u_lcd_fill_rectangle(lcd, (uint16_t)(x - x_offset), (uint16_t)(y + y_offset), (uint16_t)w, 1);

                if (s >= 0) {
                        s += fy2 * (1 - x_offset);
                        x_offset--;
                }
                s += rx2 * ((4 * y_offset) + 6);
        }
}

void u_lcd_clear(const struct u_lcd * lcd)
{
        u_lcd_fill_rectangle(lcd, 0, 0, lcd->width, lcd->height);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/


/******************************* (END OF FILE) *********************************/






