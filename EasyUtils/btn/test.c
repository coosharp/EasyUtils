#include <stdio.h>
#include <stdint.h>
#include "u_btn.h"

static uint8_t g_button_state = 0;

static const char * event_name(u_btn_event_t code)
{
    switch (code) {
        case U_BTN_EVENT_PRESSED:                return "PRESSED";
        case U_BTN_EVENT_PRESSING:               return "PRESSING";
        case U_BTN_EVENT_RELEASED:               return "RELEASED";
        case U_BTN_EVENT_CLICKED:                return "CLICKED";
        case U_BTN_EVENT_SHORT_CLICKED:          return "SHORT_CLICKED";
        case U_BTN_EVENT_DOUBLE_CLICKED:         return "DOUBLE_CLICKED";
        case U_BTN_EVENT_LONG_PRESSED:           return "LONG_PRESSED";
        case U_BTN_EVENT_LONG_PRESSING:          return "LONG_PRESSING";
        case U_BTN_EVENT_LONG_PRESSING_END:      return "LONG_PRESSING_END";
        case U_BTN_EVENT_LONG_LONG_PRESSED:      return "LONG_LONG_PRESSED";
        case U_BTN_EVENT_LONG_LONG_PRESSING_END: return "LONG_LONG_PRESSING_END";
        default:                                 return "UNKNOWN";
    }
}

static bool button_is_pressed(uint8_t button_id)
{
    (void)button_id;
    return g_button_state != 0;
}

static void print_event_cb(u_btn_event_dsc_t * event_dsc)
{
    printf("[event] %s\n", event_name(event_dsc->code));
}

static void simulate_step(struct u_btn * btn, uint8_t pressed, uint32_t ms)
{
    g_button_state = pressed;
    u_btn_increase_tick(ms);
    u_btn_loop();
}

int main(void)
{
    struct u_btn btn;

    u_btn_add(&btn, 1, button_is_pressed);

    u_btn_add_event(&btn, U_BTN_EVENT_PRESSED, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_PRESSING, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_RELEASED, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_CLICKED, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_SHORT_CLICKED, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_DOUBLE_CLICKED, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_LONG_PRESSED, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_LONG_PRESSING, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_LONG_PRESSING_END, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_LONG_LONG_PRESSED, print_event_cb, NULL);
    u_btn_add_event(&btn, U_BTN_EVENT_LONG_LONG_PRESSING_END, print_event_cb, NULL);

    printf("=== button flow test ===\n");

    /* simple click */
    printf("--- single click ---\n");
    simulate_step(&btn, 1, 20);
    for (int i = 0; i < 10; i++) {
        simulate_step(&btn, 1, 20);
    }
    simulate_step(&btn, 0, 20);

    /* double click */
    printf("--- double click ---\n");
    simulate_step(&btn, 1, 20);
    simulate_step(&btn, 0, 20);
    simulate_step(&btn, 1, 20);
    simulate_step(&btn, 0, 20);

    /* long press */
    printf("--- long press ---\n");
    simulate_step(&btn, 1, 20);
    for (int i = 0; i < 60; i++) {
        simulate_step(&btn, 1, 20);
    }
    simulate_step(&btn, 0, 20);

    /* long-long press */
    printf("--- long-long press ---\n");
    u_btn_long_long_press_en(&btn, true);
    simulate_step(&btn, 1, 20);
    for (int i = 0; i < 180; i++) {
        simulate_step(&btn, 1, 20);
    }
    simulate_step(&btn, 0, 20);

    printf("=== done ===\n");
    return 0;
}
