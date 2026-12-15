/**
 * @file u_lcd.h
 *
 */
  
#ifndef _U_LCD_H
#define _U_LCD_H


#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <stdbool.h>
/*********************
 *    DECLARATIONS
 *********************/
typedef void (* u_lcd_write_pixel_t)(uint16_t x, uint16_t y, uint32_t color, void * user_data);
typedef void (* u_lcd_write_block_t)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color, void * user_data);

struct u_lcd
{
        uint16_t width;
        uint16_t height;
        uint32_t color;

        u_lcd_write_pixel_t write_pixel;
        u_lcd_write_block_t write_block;

        void * user_data;
};
/**********************
*  GLOBAL PROTOTYPES
 **********************/
void u_lcd_draw_line            (const struct u_lcd *lcd, uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void u_lcd_draw_triangle        (const struct u_lcd *lcd,
                                 uint16_t x0, uint16_t y0,
                                 uint16_t x1, uint16_t y1,
                                 uint16_t x2, uint16_t y2);
void u_lcd_draw_rectangle       (const struct u_lcd *lcd, uint16_t x, uint16_t y,
                                 uint16_t width, uint16_t height);
void u_lcd_draw_circle          (const struct u_lcd *lcd, uint16_t x0, uint16_t y0, uint16_t radius);
void u_lcd_draw_ellipse         (const struct u_lcd *lcd, uint16_t x0, uint16_t y0,
                                 uint16_t a, uint16_t b);
void u_lcd_fill_triangle        (const struct u_lcd *lcd,
                                 uint16_t x0, uint16_t y0,
                                 uint16_t x1, uint16_t y1,
                                 uint16_t x2, uint16_t y2);
void u_lcd_fill_circle          (const struct u_lcd *lcd, uint16_t x0, uint16_t y0, uint16_t radius);
void u_lcd_fill_ellipse         (const struct u_lcd *lcd, uint16_t x0, uint16_t y0,
                                 uint16_t a, uint16_t b);
void u_lcd_clear                (const struct u_lcd *lcd);

/**********************
 *  STATIC PROTOTYPES
 **********************/
static inline void u_lcd_set_color(struct u_lcd *lcd, uint32_t color)
{
        lcd->color = color;
}

static inline void u_lcd_draw_point(const struct u_lcd *lcd, uint16_t x, uint16_t y)
{
        lcd->write_pixel(x, y, lcd->color, lcd->user_data);
}

static inline void u_lcd_fill_rectangle(const struct u_lcd *lcd, uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
        lcd->write_block(x, y, width, height, lcd->color, lcd->user_data);
}

#ifdef __cplusplus
}
#endif

#endif /*_U_LCD_H*/


/******************************* (END OF FILE) *********************************/




