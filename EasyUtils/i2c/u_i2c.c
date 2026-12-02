/**
 * @file u_i2c.c
 *
 */
  
/*********************
 *      INCLUDES
 *********************/
#include "u_i2c.h"
/**********************
 *      DEFINES
 **********************/
#define T_LOW           0       /* Time of SCL Low */
#define T_HIGH          1       /* Time of SCL High */
#define T_SU_STA        T_LOW   /* Time of Setup for Start */
#define T_HD_STA        T_HIGH  /* Time of Hold for Start */
#define T_SU_STP        T_HIGH  /* Time of Setup for Stop */
#define T_BUF           T_LOW   /* Time of Bus Free */
/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/ 

static inline void _write_sda(struct u_i2c * i2c, uint8_t level)
{
        i2c->io->write_sda(level, i2c->user_data);
}

static inline uint8_t _read_sda(struct u_i2c * i2c)
{
        return i2c->io->read_sda(i2c->user_data);
}

static inline void _write_scl(struct u_i2c * i2c, uint8_t level)
{
        i2c->io->write_scl(level, i2c->user_data);
}

static inline uint8_t _read_scl(struct u_i2c * i2c)
{
        return i2c->io->read_scl(i2c->user_data);
}

static inline void _delay_us(struct u_i2c * i2c, uint32_t num)
{
        i2c->io->delay_us(num);
}

static void _start_communication(struct u_i2c * i2c)
{
        if(!_read_sda(i2c)) {
                _write_scl(i2c, 0);
                _delay_us(i2c, i2c->delays[T_LOW]);
                _write_scl(i2c, 1);
                _delay_us(i2c, i2c->delays[T_SU_STA]);
        }

        _write_sda(i2c, 0);
        _delay_us(i2c, i2c->delays[T_HD_STA]);

        _write_scl(i2c, 0);
        _delay_us(i2c, i2c->delays[T_LOW]);
}

static void _repeated_start_communication(struct u_i2c * i2c)
{
        _write_sda(i2c, 1);
        _write_scl(i2c, 1);
        _delay_us(i2c, i2c->delays[T_HIGH]);

        _delay_us(i2c, i2c->delays[T_SU_STA]);

        _start_communication(i2c);
}

static void _stop_communication(struct u_i2c * i2c)
{
        _write_sda(i2c, 0);
        _delay_us(i2c, i2c->delays[T_LOW]);

        _write_scl(i2c, 1);
        _delay_us(i2c, i2c->delays[T_HIGH]);

        _delay_us(i2c, i2c->delays[T_SU_STP]);
        _write_sda(i2c, 1);
        _delay_us(i2c, i2c->delays[T_BUF]);
}

static void _write_bit(struct u_i2c * i2c, uint8_t bit)
{
        _write_sda(i2c, bit);
        _write_scl(i2c, 1);
        _delay_us(i2c, i2c->delays[T_HIGH]);
        _write_scl(i2c, 0);
        _delay_us(i2c, i2c->delays[T_LOW]);
}

static uint8_t _read_bit(struct u_i2c * i2c)
{
        uint8_t bit;

        _write_sda(i2c, 1);

        _write_scl(i2c, 1);
        _delay_us(i2c, i2c->delays[T_HIGH]);

        bit = _read_sda(i2c);

        _write_scl(i2c, 0);
        _delay_us(i2c, i2c->delays[T_LOW]);

        return bit;
}

static uint8_t _write_byte(struct u_i2c * i2c, uint8_t byte)
{
        uint8_t mask = 0x80;

        do {
                _write_bit(i2c, byte & mask);
        } while(mask >>= 1);

        return _read_bit(i2c);
}

static uint8_t _read_byte(struct u_i2c * i2c)
{
	unsigned int byte = 1U;

	do {
		byte <<= 1;
		byte |= _read_bit(i2c);
	} while (!(byte & (1 << 8)));

	return byte;
}

int u_i2c_transfer(struct u_i2c * i2c, struct u_i2c_msg * msgs, uint8_t num_msgs, uint16_t slave_addr)
{
        uint8_t * buf;
        uint8_t * buf_end;
        unsigned int flags;
        int result = -1;

        if(!num_msgs) return result;
        /* Initial Start condition */
        flags = U_I2C_MSG_RESTART;

        /* Make sure we're in a good state so slave recognises the Start */
        _write_scl(i2c, 1);
        flags |= U_I2C_MSG_STOP;

        do
        {
                /* Stop flag from previous message? */
                if(flags & U_I2C_MSG_STOP) {
                        _stop_communication(i2c);
                }

                /* Forget old flags except start flag */
                flags &= U_I2C_MSG_RESTART;

                /* Start condition? */
                if(flags & U_I2C_MSG_RESTART) {
                        _start_communication(i2c);
                }
                else if(msgs->flags & U_I2C_MSG_RESTART) {
                        _repeated_start_communication(i2c);
                }

                /* Get flags for new message */
                flags |= msgs->flags;

                /* Send address after any Start condition */
                if(flags & U_I2C_MSG_RESTART) {
                        unsigned int byte0 = slave_addr << 1;

                        byte0 |= (flags & U_I2C_MSG_RW_MASK) == U_I2C_MSG_READ;
                        if(!_write_byte(i2c, byte0)) {
                                goto finish;
                        }
                        flags &= ~U_I2C_MSG_RESTART;
                }

                /* Transfer data */
                buf = msgs->buf;
                buf_end = buf + msgs->len;

                if((flags & U_I2C_MSG_RW_MASK) == U_I2C_MSG_READ) {
                        /* Read */
                        while(buf < buf_end) {
                                *buf++ = _read_byte(i2c);
                                /* ACK the byte, except for the last one */
                                _write_bit(i2c, buf == buf_end);
                        }
                }
                else {
                        /* Write */
                        while(buf < buf_end) {
                                if(!_write_byte(i2c, *buf++)) {
                                        goto finish;
                                }
                        }
                }

                /* Next message */
                msgs++;
                num_msgs--;

        } while (num_msgs);

        /* Complete without error */
        result = 0;

finish:
        _stop_communication(i2c);
        
        return result;
}

int u_i2c_recover_bus(struct u_i2c * i2c)
{
        _start_communication(i2c);

        for(int i = 0; i < 9; i++) {
                _write_bit(i2c, 1);
        }

        _repeated_start_communication(i2c);
        _stop_communication(i2c);

        if(_read_sda(i2c)) {
                return 0;
        }
        else {
                return -1;
        }
}

void u_i2c_init(struct u_i2c * i2c, const struct u_i2c_io * io, void * user_data, enum u_i2c_speed speed)
{
        i2c->io = io;
        i2c->user_data = user_data;

        switch(speed) 
        {
                case U_I2C_SPEED_100K:
                        i2c->delays[T_LOW] = 5;
                        i2c->delays[T_HIGH] = 4;
                        break;
                case U_I2C_SPEED_200K:
                        i2c->delays[T_LOW] = 3;
                        i2c->delays[T_HIGH] = 3;
                        break;
                case U_I2C_SPEED_400K:
                        i2c->delays[T_LOW] = 1;
                        i2c->delays[T_HIGH] = 1;
                        break;
                default:
                        i2c->delays[T_LOW] = 5;
                        i2c->delays[T_HIGH] = 4;
        }
}



/**********************
 *   STATIC FUNCTIONS
 **********************/



/******************************* (END OF FILE) *********************************/



