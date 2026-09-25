/**
 * @file u_btn.c
 *
 */
  
/*********************
 *      INCLUDES
 *********************/
#include "u_btn.h"
/**********************
 *  STATIC PROTOTYPES
 **********************/
static void btn_proc(struct u_btn * btn);
static void _add_btn(struct u_btn * btn);
static void _remove_btn(struct u_btn * btn);
/**********************
 *  STATIC PROTOTYPES
 **********************/
static struct u_btn * tBtnList = NULL;
static uint32_t ulTicks = 0;
/**********************
 *   GLOBAL FUNCTIONS
 **********************/ 
void u_btn_loop(void)
{
        struct u_btn * btn_node = tBtnList;

        while (btn_node != NULL) {
                btn_proc(btn_node);
                btn_node = btn_node->next;
        }
}

void u_btn_add(struct u_btn * btn, uint8_t button_id, u_btn_is_pressed_cb_t is_pressed_cb)
{
        btn->button_id = button_id;
        btn->is_pressed_cb = is_pressed_cb;
        btn->paused = false;
        btn->current_pressed = false;
        btn->last_tick = 0;
        btn->press_time = 0;
        btn->debounce_tick = 0;
        btn->last_click_tick = 0;
        btn->click_tick = 0;
        btn->long_press_repeat_cnt = 0;
        btn->long_press_repeat_period = U_BTN_LONG_PRESS_REPEAT_PERIOD_MS;
        btn->long_long_press_enable = false;
        btn->long_long_press_time = 0;
        btn->state = U_BTN_STATE_IDLE;
        btn->event_dsc_cnt = 0;

        _add_btn(btn);
}

void u_btn_remove(struct u_btn * btn)
{
        _remove_btn(btn);
}

void u_btn_increase_tick(uint32_t tick_period)
{
        ulTicks += tick_period;
}

void u_btn_pause(struct u_btn * btn)
{
        btn->paused = true;
}


void u_btn_resume(struct u_btn * btn)
{
        btn->paused = false;
}

void u_btn_long_long_press_en(struct u_btn * btn, bool enable)
{
        btn->long_long_press_enable = enable;
}

void u_btn_set_stop_processing(struct u_btn * btn, u_btn_event_cb_t event_cb, bool stop_processing)
{
        uint32_t i = 0;
        for(i = 0; i < btn->event_dsc_cnt; i++) {
                if(btn->event_dsc[i].event_cb == event_cb) {
                        btn->event_dsc[i].stop_processing = stop_processing;
                        break;
                }
        }
}

bool u_btn_add_event(struct u_btn * btn, u_btn_event_t code, u_btn_event_cb_t event_cb, void * param)
{
        if(btn->event_dsc_cnt >= U_BTN_EVENT_MAX)
                return false;

        btn->event_dsc[btn->event_dsc_cnt].code = code;
        btn->event_dsc[btn->event_dsc_cnt].event_cb = event_cb;
        btn->event_dsc[btn->event_dsc_cnt].param = param;
        btn->event_dsc_cnt++;

        return true;
}

bool u_btn_remove_event(struct u_btn * btn, u_btn_event_cb_t event_cb)
{
        uint32_t write_idx = 0;

        for (uint32_t read_idx = 0; read_idx < btn->event_dsc_cnt; read_idx++) {
                if (btn->event_dsc[read_idx].event_cb != event_cb) {
                        if (write_idx != read_idx) {
                                btn->event_dsc[write_idx] = btn->event_dsc[read_idx];
                        }
                        write_idx++;
                }
        }

        bool removed = (write_idx != btn->event_dsc_cnt);  
        btn->event_dsc_cnt = write_idx;

        return removed;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static bool send_event_core(struct u_btn * btn, u_btn_event_t code)
{
        uint32_t i = 0;
        u_btn_event_dsc_t * event_dsc = &btn->event_dsc[0];

        for(i = 0; i < btn->event_dsc_cnt; i++) {
                if(event_dsc[i].code == code && event_dsc[i].event_cb != NULL) {
                        event_dsc[i].event_cb(&event_dsc[i]);
                        if(event_dsc[i].stop_processing) {
                                return false;
                        }  
                }
        }
        return true;
}

static void btn_proc(struct u_btn * btn)
{
        if(!btn || btn->paused) return;

        uint32_t now_tick = ulTicks;
        uint32_t elapsed_time = now_tick - btn->last_tick;
        btn->last_tick = now_tick;

        bool new_pressed = u_btn_is_pressed(btn);
        bool state_changed = (new_pressed != btn->current_pressed);

        /* Debounce */
        if(state_changed) {
                if(btn->debounce_tick == 0) {
                        btn->debounce_tick = now_tick;
                }
                else if(now_tick - btn->debounce_tick >= U_BTN_DEBOUNCE_PERIOD_MS) {
                        btn->debounce_tick = 0;
                        btn->current_pressed = new_pressed;
                }
                else {
                        return;
                }
        }
        else {
                btn->debounce_tick = 0;
        }

        bool pressed = btn->current_pressed;

        switch (btn->state)
        {
                case U_BTN_STATE_IDLE:
                        if(pressed) {
                                btn->event = U_BTN_EVENT_PRESSED;
                                btn->state = U_BTN_STATE_PRESS;
                                if(true != send_event_core(btn, U_BTN_EVENT_PRESSED)) return;
                        }
                        break;
                
                case U_BTN_STATE_PRESS:
                        if(!pressed) {
                                btn->event = U_BTN_EVENT_RELEASED;
                                btn->state = U_BTN_STATE_RELEASE;
                                btn->press_time = 0;
                                btn->last_click_tick = btn->click_tick;
                                btn->click_tick = now_tick;
                                if(true != send_event_core(btn, U_BTN_EVENT_CLICKED)) return;
                                if(true != send_event_core(btn, U_BTN_EVENT_RELEASED)) return;
                        }
                        else {
                                btn->press_time += elapsed_time;
                                
                                if(btn->press_time >= U_BTN_LONG_PRESS_PERIOD_MS) {
                                        btn->event = U_BTN_EVENT_LONG_PRESSED;
                                        btn->state = U_BTN_STATE_LONG_PRESS;
                                        btn->long_long_press_time = btn->press_time;
                                        btn->press_time = 0;
                                        if(true != send_event_core(btn, U_BTN_EVENT_LONG_PRESSED)) return;
                                }
                                else {
                                        btn->event = U_BTN_EVENT_PRESSING;
                                        if(true != send_event_core(btn, U_BTN_EVENT_PRESSING)) return;
                                }
                        }
                        break;

                case U_BTN_STATE_LONG_PRESS:
                        if(pressed) {
                                btn->press_time += elapsed_time;
                                btn->long_long_press_time += elapsed_time;

                                if(btn->long_long_press_enable && btn->long_long_press_time >= U_BTN_LONG_LONG_PRESS_PERIOD_MS) {
                                        btn->event = U_BTN_EVENT_LONG_LONG_PRESSED;
                                        btn->state = U_BTN_STATE_LONG_LONG_PRESS;
                                        btn->long_long_press_time = 0;
                                        if(true != send_event_core(btn, U_BTN_EVENT_LONG_LONG_PRESSED)) return;
                                        break;
                                }

                                if(btn->press_time >= 
                                   (btn->long_press_repeat_period == 0 ? U_BTN_LONG_PRESS_REPEAT_PERIOD_MS : btn->long_press_repeat_period)) 
                                {
                                        btn->event = U_BTN_EVENT_LONG_PRESSING;
                                        btn->press_time = 0;
                                        btn->long_press_repeat_cnt++;

                                        uint32_t new_period = U_BTN_LONG_PRESS_REPEAT_PERIOD_MS + 
                                                        150 * 1000 / (1000 + btn->long_press_repeat_cnt * 80);
                                        if(new_period < 50) new_period = 50;
                                        btn->long_press_repeat_period = new_period;

                                        if(true != send_event_core(btn, U_BTN_EVENT_LONG_PRESSING)) return;
                                }       
                        }
                        else {
                                btn->event = U_BTN_EVENT_LONG_PRESSING_END;
                                btn->state = U_BTN_STATE_IDLE;
                                btn->press_time = 0;
                                btn->long_press_repeat_cnt = 0;
                                btn->long_press_repeat_period = U_BTN_LONG_PRESS_REPEAT_PERIOD_MS;
                                if(true != send_event_core(btn, U_BTN_EVENT_CLICKED)) return;
                                if(true != send_event_core(btn, U_BTN_EVENT_LONG_PRESSING_END)) return;
                        }
                        break;

                case U_BTN_STATE_RELEASE:
                        if(pressed) {
                                btn->event = U_BTN_EVENT_PRESSED;
                                btn->state = U_BTN_STATE_PRESS;
                                if(true != send_event_core(btn, U_BTN_EVENT_PRESSED)) return;
                        }
                        else {
                                btn->state = U_BTN_STATE_IDLE;

                                if((btn->click_tick - btn->last_click_tick) < U_BTN_DOUBLE_CLICK_PERIOD_MS) {
                                        btn->event = U_BTN_EVENT_DOUBLE_CLICKED;
                                        if(true != send_event_core(btn, U_BTN_EVENT_DOUBLE_CLICKED)) return;
                                }
                                else {
                                        btn->event = U_BTN_EVENT_SHORT_CLICKED;
                                        if(true != send_event_core(btn, U_BTN_EVENT_SHORT_CLICKED)) return;
                                }
                        }
                        break;

                case U_BTN_STATE_LONG_LONG_PRESS:
                        if(!pressed) {
                                btn->event = U_BTN_EVENT_LONG_LONG_PRESSING_END;
                                btn->state = U_BTN_STATE_IDLE;
                                btn->press_time = 0;
                                if(true != send_event_core(btn, U_BTN_EVENT_LONG_LONG_PRESSING_END)) return;
                        }
                        break;

                default:
                        break;
        }
}

static void _add_btn(struct u_btn * btn)
{
        btn->next = tBtnList;
        tBtnList = btn;
}

static void _remove_btn(struct u_btn * btn)
{
        struct u_btn ** pp = &tBtnList;

        while(*pp != NULL) {
                if(*pp == btn) {
                        *pp = btn->next;
                        return;
                }
                pp = &((*pp)->next);
        }
}

/******************************* (END OF FILE) *********************************/

