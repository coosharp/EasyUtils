/**
 * @file u_tft.h
 *
 */
  
#ifndef _U_TFT_H
#define _U_TFT_H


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
typedef void (* u_tft_write_pixel_t)(uint16_t x, uint16_t y, uint32_t color, void * user_data);
typedef void (* u_tft_write_block_t)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color, void * user_data);

struct u_tft
{
        uint16_t width;
        uint16_t height;
        uint32_t color;

        u_tft_write_pixel_t write_pixel;
        u_tft_write_block_t write_block;

        void * user_data;
};
/**********************
*  GLOBAL PROTOTYPES
 **********************/
void u_tft_draw_line            (const struct u_tft *tft, uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void u_tft_draw_triangle        (const struct u_tft *tft,
                                 uint16_t x0, uint16_t y0,
                                 uint16_t x1, uint16_t y1,
                                 uint16_t x2, uint16_t y2);
void u_tft_draw_rectangle       (const struct u_tft *tft, uint16_t x, uint16_t y,
                                 uint16_t width, uint16_t height);
void u_tft_draw_circle          (const struct u_tft *tft, uint16_t x0, uint16_t y0, uint16_t radius);
void u_tft_draw_ellipse         (const struct u_tft *tft, uint16_t x0, uint16_t y0,
                                 uint16_t a, uint16_t b);
void u_tft_fill_triangle        (const struct u_tft *tft,
                                 uint16_t x0, uint16_t y0,
                                 uint16_t x1, uint16_t y1,
                                 uint16_t x2, uint16_t y2);
void u_tft_fill_circle          (const struct u_tft *tft, uint16_t x0, uint16_t y0, uint16_t radius);
void u_tft_fill_ellipse         (const struct u_tft *tft, uint16_t x0, uint16_t y0,
                                 uint16_t a, uint16_t b);
void u_tft_clear                (const struct u_tft *tft);

/**********************
 *  STATIC PROTOTYPES
 **********************/
static inline void u_tft_set_color(struct u_tft *tft, uint32_t color)
{
        tft->color = color;
}

static inline void u_tft_draw_point(const struct u_tft *tft, uint16_t x, uint16_t y)
{
        tft->write_pixel(x, y, tft->color, tft->user_data);
}

static inline void u_tft_fill_rectangle(const struct u_tft *tft, uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
        tft->write_block(x, y, width, height, tft->color, tft->user_data);
}

#ifdef __cplusplus
}
#endif

#endif /*_U_TFT_H*/


/******************************* (END OF FILE) *********************************/




