/**
 * @file u_mbus.c
 *
 */
  
/*********************
 *      INCLUDES
 *********************/
#include "u_mbus.h"
/**********************
 *  STATIC PROTOTYPES
 **********************/
static void _add_subscriber(struct u_mbus_subscriber * s, uint32_t channel);
static void _remove_subscriber(struct u_mbus_subscriber * s);
/**********************
 *  STATIC VARIABLES
 **********************/
static struct u_mbus_subscriber * tpChannel[U_MBUS_CHN_MAX] = {NULL};
/**********************
 *   GLOBAL FUNCTIONS
 **********************/ 
int u_mbus_subscribe(struct u_mbus_subscriber * s, uint32_t channel, u_mbus_cb_t callback, bool is_async, void * user_data)
{
	if(channel >= U_MBUS_CHN_MAX) return -1;

        struct u_mbus_subscriber ** pp = &tpChannel[channel];
        while(*pp) {
                if(*pp == s) return -1;
                pp = &(*pp)->next[channel];
        }

        s->callback[channel]            = callback;
        s->is_async[channel]            = is_async;
        s->async_signal[channel]        = 0;
        s->user_data[channel]           = user_data;

        _add_subscriber(s, channel);

        return 0;
}

void u_mbus_unsubscribe(struct u_mbus_subscriber * s)
{
        _remove_subscriber(s);
}

int u_mbus_async_wait(struct u_mbus_subscriber * s, uint32_t channel)
{
        if(channel >= U_MBUS_CHN_MAX) return -1;

        while(s->async_signal[channel]) {
                s->channel = channel;
                s->async_signal[channel]--;
                u_mbus_cb_t callback = s->callback[channel];
                if(callback)
                        callback(s);
        }
        return 0;
}

int u_mbus_publish(uint32_t channel, const void * payload)
{
        if(channel >= U_MBUS_CHN_MAX) return -1;

        struct u_mbus_subscriber * s_node = tpChannel[channel];

        while(s_node != NULL) {
                s_node->channel = channel;
                s_node->payload[channel] = payload;
                if(s_node->is_async[channel]) {
                        s_node->async_signal[channel]++;
                }
                else {
                        u_mbus_cb_t callback = s_node->callback[channel];
                        if(callback)
                                callback(s_node);
                }
                s_node = s_node->next[channel];
        }
        return 0;
}


/**********************
 *   STATIC FUNCTIONS
 **********************/
static void _add_subscriber(struct u_mbus_subscriber * s, uint32_t channel)
{
        s->next[channel] = tpChannel[channel];
        tpChannel[channel] = s;
}

static void _remove_subscriber(struct u_mbus_subscriber * s)
{
        for(uint32_t i = 0; i < U_MBUS_CHN_MAX; i++) {
                struct u_mbus_subscriber ** pp = &tpChannel[i];
                while(*pp) {
                        if(*pp == s) {
                                s->async_signal[i] = 0;
                                *pp = s->next[i];
                                break;
                        }
                        pp = &(*pp)->next[i];
                }
        }
}


/******************************* (END OF FILE) *********************************/
