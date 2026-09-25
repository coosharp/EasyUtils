/**
 * @file u_btn.h
 *
 */
  
#ifndef _U_BTN_H
#define _U_BTN_H


#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <stdbool.h>
/*********************
 *      DEFINE
 *********************/
#define U_BTN_EVENT_MAX                    32
#define U_BTN_DEBOUNCE_PERIOD_MS           20
#define U_BTN_DOUBLE_CLICK_PERIOD_MS       300
#define U_BTN_LONG_PRESS_PERIOD_MS         1000
#define U_BTN_LONG_PRESS_REPEAT_PERIOD_MS  200
#define U_BTN_LONG_LONG_PRESS_PERIOD_MS    3000
/*********************
 *    DECLARATIONS
 *********************/

typedef struct u_btn_event_dsc u_btn_event_dsc_t;
typedef void (* u_btn_event_cb_t)(u_btn_event_dsc_t * event_dsc);
typedef bool (* u_btn_is_pressed_cb_t)(uint8_t button_id);

typedef enum 
{
        U_BTN_EVENT_PRESSED    = 1,
        U_BTN_EVENT_PRESSING,
        U_BTN_EVENT_RELEASED,
        U_BTN_EVENT_CLICKED,
        U_BTN_EVENT_SHORT_CLICKED,
        U_BTN_EVENT_DOUBLE_CLICKED,
        U_BTN_EVENT_LONG_PRESSED,
        U_BTN_EVENT_LONG_PRESSING,
        U_BTN_EVENT_LONG_PRESSING_END,
        U_BTN_EVENT_LONG_LONG_PRESSED,
        U_BTN_EVENT_LONG_LONG_PRESSING_END,
        U_BTN_EVENT_ALL
} u_btn_event_t;

typedef enum 
{
        U_BTN_STATE_IDLE    = 0,
        U_BTN_STATE_PRESS,
        U_BTN_STATE_RELEASE,
        U_BTN_STATE_LONG_PRESS,
        U_BTN_STATE_LONG_LONG_PRESS,
} u_btn_state_t;



struct u_btn_event_dsc
{
        bool stop_processing;
        u_btn_event_t code;
        u_btn_event_cb_t event_cb;
        void * param;
};


struct u_btn
{
        struct u_btn * next;

        bool        paused;
        bool        current_pressed;
        uint32_t    last_tick;  
        uint32_t    press_time;                                 
        uint32_t    debounce_tick;

        uint32_t    last_click_tick;
        uint32_t    click_tick;

        uint8_t     long_press_repeat_cnt;
        uint32_t    long_press_repeat_period;

        bool        long_long_press_enable;
        uint32_t    long_long_press_time;

        uint8_t     button_id;                
        u_btn_is_pressed_cb_t        is_pressed_cb; 

        u_btn_event_t event;
        u_btn_state_t state;

        u_btn_event_dsc_t event_dsc[U_BTN_EVENT_MAX];
        uint32_t event_dsc_cnt;
};


void u_btn_loop                 (void);
void u_btn_add                  (struct u_btn * btn, uint8_t button_id, u_btn_is_pressed_cb_t is_pressed_cb);
void u_btn_remove               (struct u_btn * btn);
void u_btn_increase_tick        (uint32_t tick_period);
void u_btn_pause                (struct u_btn * btn);
void u_btn_resume               (struct u_btn * btn);
void u_btn_long_long_press_en   (struct u_btn * btn, bool enable);
void u_btn_set_stop_processing  (struct u_btn * btn, u_btn_event_cb_t event_cb, bool stop_processing);
bool u_btn_add_event            (struct u_btn * btn, u_btn_event_t code, u_btn_event_cb_t event_cb, void * param);
bool u_btn_remove_event         (struct u_btn * btn, u_btn_event_cb_t event_cb);

/**********************
 *  STATIC PROTOTYPES
 **********************/
static inline u_btn_event_t u_btn_get_event_code(struct u_btn_event_dsc * event_dsc)
{
    return event_dsc->code;
}


static inline bool u_btn_is_pressed(struct u_btn * btn)
{
    return btn->is_pressed_cb(btn->button_id);
}


#ifdef __cplusplus
}
#endif

#endif /*_U_BTN_H*/


/******************************* (END OF FILE) *********************************/




