/**
 * @file u_fifo.h
 *
 */
  
#ifndef _U_FIFO_H
#define _U_FIFO_H


#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
/*********************
 *    DECLARATIONS
 *********************/
struct u_fifo
{
        uint32_t read_index;
        uint32_t write_index;
        uint32_t mask;
        uint32_t element_size;
        void * buffer;
};

/**********************
*  GLOBAL PROTOTYPES
 **********************/
bool            u_fifo_init     (struct u_fifo *fifo, void *buffer, uint32_t buffer_size, uint32_t element_size);
void            u_fifo_reset    (struct u_fifo *fifo);
uint32_t        u_fifo_push     (struct u_fifo *fifo, const void *src, uint32_t length);
uint32_t        u_fifo_pop      (struct u_fifo *fifo, void *dst, uint32_t length);
uint32_t        u_fifo_peek     (struct u_fifo *fifo, void *dst, uint32_t length, uint32_t offset);
uint32_t        u_fifo_poke     (struct u_fifo *fifo, const void *src, uint32_t length, uint32_t offset);
/**********************
 *  STATIC PROTOTYPES
 **********************/
static inline bool u_fifo_is_empty(struct u_fifo * fifo)
{
        return ((fifo->read_index == fifo->write_index) ? true : false);
}

static inline bool u_fifo_is_full(struct u_fifo * fifo)
{
        return ((fifo->write_index - fifo->read_index) == fifo->mask + 1) ? true : false;
}

static inline uint32_t u_fifo_get_unused(struct u_fifo * fifo)
{
        return (fifo->mask + 1) - (fifo->write_index - fifo->read_index);
}


#ifdef __cplusplus
}
#endif

#endif /*_U_FIFO_H*/


/******************************* (END OF FILE) *********************************/






