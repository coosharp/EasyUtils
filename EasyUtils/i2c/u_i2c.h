/**
 * @file u_i2c.h
 *
 */
  
#ifndef _U_I2C_H
#define _U_I2C_H


#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
/*********************
 *    DECLARATIONS
 *********************/
typedef void (* u_i2c_write_sda_t)(uint8_t level, void * user_data);
typedef void (* u_i2c_write_scl_t)(uint8_t level, void * user_data);
typedef uint8_t (* u_i2c_read_sda_t)(void * user_data);
typedef uint8_t (* u_i2c_read_scl_t)(void * user_data);
typedef void (* u_i2c_delay_us_t)(uint32_t num);

enum u_i2c_speed
{
        U_I2C_SPEED_100K        = 0x00,
        U_I2C_SPEED_200K        = 0x01,
        U_I2C_SPEED_400K        = 0x02,
};
 
enum u_i2c_msg_flag
{
        U_I2C_MSG_WRITE         = 0x00,
        U_I2C_MSG_READ          = 0x00,
        U_I2C_MSG_RW_MASK       = 0x00,
        U_I2C_MSG_STOP          = 0x01,
        U_I2C_MSG_RESTART       = 0x02,
        u_I2C_MSG_ADDR_10_BITS  = 0x04,
};

struct u_i2c_msg
{
        uint8_t * buf;
        uint32_t len;
        uint8_t flags;
};

struct u_i2c_io 
{
    u_i2c_write_sda_t write_sda;
    u_i2c_write_scl_t write_scl;
    u_i2c_read_sda_t read_sda;
    u_i2c_read_scl_t read_scl;
    u_i2c_delay_us_t delay_us;
};

struct u_i2c
{
        const struct u_i2c_io * io;
        void * user_data;
        uint8_t delays[2];
};

/**********************
*  GLOBAL PROTOTYPES
 **********************/
void u_i2c_init(struct u_i2c *i2c, const struct u_i2c_io *io,
                void *user_data, enum u_i2c_speed speed);
int u_i2c_transfer(struct u_i2c *i2c, struct u_i2c_msg *msgs,
                   uint8_t num_msgs, uint16_t slave_addr);
int u_i2c_recover_bus(struct u_i2c *i2c);

/**********************
 *  STATIC PROTOTYPES
 **********************/

#ifdef __cplusplus
}
#endif

#endif /*_U_I2C_H*/


/******************************* (END OF FILE) *********************************/







