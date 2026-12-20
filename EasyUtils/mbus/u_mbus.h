/**
 * @file u_mbus.h
 *
 */
  
#ifndef _U_MBUS_H
#define _U_MBUS_H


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

enum u_mbus_channel
{
        U_MBUS_CHN_1,
        U_MBUS_CHN_2,
        U_MBUS_CHN_3,
        U_MBUS_CHN_4,
        U_MBUS_CHN_5,

        U_MBUS_CHN_MAX
};

typedef struct u_mbus_subscriber u_mbus_subscriber_t;
typedef void (* u_mbus_cb_t)(u_mbus_subscriber_t * s);

struct u_mbus_subscriber
{
        struct u_mbus_subscriber * next[U_MBUS_CHN_MAX];

        uint32_t channel;

        bool is_async[U_MBUS_CHN_MAX];

        uint32_t async_signal[U_MBUS_CHN_MAX];

        u_mbus_cb_t callback[U_MBUS_CHN_MAX];

        const void * payload[U_MBUS_CHN_MAX];

        void * user_data[U_MBUS_CHN_MAX];
};



/**********************
*  GLOBAL PROTOTYPES
 **********************/
int u_mbus_subscribe(struct u_mbus_subscriber * s, uint32_t channel, u_mbus_cb_t callback, bool is_async, void * user_data);
void u_mbus_unsubscribe(struct u_mbus_subscriber * s);
int u_mbus_async_wait(struct u_mbus_subscriber * s, uint32_t channel);
int u_mbus_publish(uint32_t channel, const void * payload);
/**********************
 *  STATIC PROTOTYPES
 **********************/

#ifdef __cplusplus
}
#endif

#endif /*_U_MBUS_H*/


/******************************* (END OF FILE) *********************************/




