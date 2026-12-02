/**
 * @file u_fifo.c
 *
 */
  
/*********************
 *      INCLUDES
 *********************/
#include "u_fifo.h"
/**********************
 *  STATIC PROTOTYPES
 **********************/
static void _fifo_write(struct u_fifo * fifo, const void * src, uint32_t length, uint32_t offset);
static void _fifo_read(struct u_fifo * fifo, void * dst, uint32_t length, uint32_t offset);
/**********************
 *   GLOBAL FUNCTIONS
 **********************/ 
bool u_fifo_init(struct u_fifo * fifo, void * buffer, uint32_t buffer_size, uint32_t element_size)
{
        if(buffer_size == 0 || element_size == 0) return false;
        if(buffer_size & (buffer_size - 1)) return false; /* buffer_size must be a power of 2 */

        fifo->buffer = buffer;
        fifo->mask = buffer_size - 1;
        fifo->element_size = element_size;
        fifo->read_index = 0;
        fifo->write_index = 0;
        return true;
}

void u_fifo_reset(struct u_fifo * fifo)
{
        fifo->read_index = 0;
        fifo->write_index = 0;
}

uint32_t u_fifo_push(struct u_fifo * fifo, const void * src, uint32_t length)
{
        uint32_t unused = u_fifo_get_unused(fifo);
        if(length > unused) {
                length = unused;
        }

        _fifo_write(fifo, src, length, fifo->write_index);
        fifo->write_index += length;

        return length;
}

uint32_t u_fifo_pop(struct u_fifo * fifo, void * dst, uint32_t length)
{
        uint32_t used = fifo->write_index - fifo->read_index;
        if(length > used) {
                length = used;
        }

        _fifo_read(fifo, dst, length, fifo->read_index);
        fifo->read_index += length;

        return length;
}

uint32_t u_fifo_peek(struct u_fifo *fifo, void *dst, uint32_t length, uint32_t offset)
{
        uint32_t used = fifo->write_index - fifo->read_index;

        if(offset >= used) return 0;
        if(length > used - offset) length = used - offset;

        _fifo_read(fifo, dst, length, fifo->read_index + offset);
        return length;
}

uint32_t u_fifo_poke(struct u_fifo *fifo, const void *src, uint32_t length, uint32_t offset)
{
        uint32_t used = fifo->write_index - fifo->read_index;

        if(offset >= used) return 0;
        if(length > used - offset) length = used - offset;

        _fifo_write(fifo, src, length, fifo->read_index + offset);
        return length;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void _fifo_write(struct u_fifo * fifo, const void * src, uint32_t length, uint32_t offset)
{
        uint32_t total_size = fifo->mask + 1;
        uint32_t element_size = fifo->element_size;
        uint32_t first_part_size = 0;
        uint32_t remaining_size = 0;

        offset &= fifo->mask;

        if(element_size != 1) {
                offset *= element_size;
                total_size *= element_size;
                length *= element_size;
        }

        remaining_size = total_size - offset;
        first_part_size = (length > remaining_size) ? remaining_size : length;

        memcpy(fifo->buffer + offset, src, first_part_size);
        if(first_part_size < length) 
                memcpy(fifo->buffer, src + first_part_size, length - first_part_size);
}

static void _fifo_read(struct u_fifo * fifo, void * dst, uint32_t length, uint32_t offset)
{
        uint32_t total_size = fifo->mask + 1;
        uint32_t element_size = fifo->element_size;
        uint32_t first_part_size = 0;
        uint32_t remaining_size = 0;

        offset &= fifo->mask;

        if(element_size != 1) {
                offset *= element_size;
                total_size *= element_size;
                length *= element_size;
        }

        remaining_size = total_size - offset;
        first_part_size = (length > remaining_size) ? remaining_size : length;

        memcpy(dst, fifo->buffer + offset, first_part_size);
        if(first_part_size < length) 
                memcpy(dst + first_part_size, fifo->buffer, length - first_part_size);
}

/******************************* (END OF FILE) *********************************/


