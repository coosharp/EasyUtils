#include <stdio.h>

#include "u_mbus.h"

struct callback_state
{
    unsigned int calls;
    uint32_t channel;
    const void * payload;
};

static unsigned int failures;

static void check(bool passed, const char *name)
{
    printf("[%s] %s\n", passed ? "PASS" : "FAIL", name);
    if (!passed) {
        failures++;
    }
}

static void record_callback(u_mbus_subscriber_t *subscriber)
{
    struct callback_state *state =
        (struct callback_state *)subscriber->user_data[subscriber->channel];

    state->calls++;
    state->channel = subscriber->channel;
    state->payload = subscriber->payload[subscriber->channel];
}

int main(void)
{
    u_mbus_subscriber_t sync_subscriber = {0};
    u_mbus_subscriber_t second_subscriber = {0};
    u_mbus_subscriber_t async_subscriber = {0};
    struct callback_state sync_state = {0};
    struct callback_state second_state = {0};
    struct callback_state async_state = {0};
    const int first_payload = 1;
    const int second_payload = 2;
    const int other_channel_payload = 3;

    check(u_mbus_subscribe(&sync_subscriber, U_MBUS_CHN_1, record_callback,
                           false, &sync_state) == 0,
          "subscribe synchronous listener");
    check(u_mbus_subscribe(&sync_subscriber, U_MBUS_CHN_1, record_callback,
                           false, &sync_state) == -1,
          "reject duplicate subscription");
    check(u_mbus_subscribe(&sync_subscriber, U_MBUS_CHN_MAX, record_callback,
                           false, &sync_state) == -1,
          "reject invalid subscription channel");
    check(u_mbus_subscribe(&second_subscriber, U_MBUS_CHN_1, record_callback,
                           false, &second_state) == 0,
          "subscribe second listener");
    check(u_mbus_subscribe(&sync_subscriber, U_MBUS_CHN_3, record_callback,
                           false, &sync_state) == 0,
          "subscribe same listener on another channel");

    check(u_mbus_publish(U_MBUS_CHN_1, &first_payload) == 0 &&
          sync_state.calls == 1 && sync_state.channel == U_MBUS_CHN_1 &&
          sync_state.payload == &first_payload &&
          second_state.calls == 1 && second_state.channel == U_MBUS_CHN_1 &&
          second_state.payload == &first_payload,
          "publish to synchronous listeners");
    check(u_mbus_publish(U_MBUS_CHN_3, &other_channel_payload) == 0 &&
          sync_state.calls == 2 && sync_state.channel == U_MBUS_CHN_3 &&
          sync_state.payload == &other_channel_payload,
          "publish on second subscribed channel");
    check(u_mbus_publish(U_MBUS_CHN_MAX, &first_payload) == -1,
          "reject publish on invalid channel");

    check(u_mbus_subscribe(&async_subscriber, U_MBUS_CHN_2, record_callback,
                           true, &async_state) == 0,
          "subscribe asynchronous listener");
    check(u_mbus_publish(U_MBUS_CHN_2, &first_payload) == 0 &&
          u_mbus_publish(U_MBUS_CHN_2, &second_payload) == 0 &&
          async_state.calls == 0,
          "queue asynchronous notifications");
    check(u_mbus_async_wait(&async_subscriber, U_MBUS_CHN_2) == 0 &&
          async_state.calls == 2 && async_state.channel == U_MBUS_CHN_2 &&
          async_state.payload == &second_payload,
          "dispatch queued asynchronous notifications");
    check(u_mbus_async_wait(&async_subscriber, U_MBUS_CHN_MAX) == -1,
          "reject wait on invalid channel");

    u_mbus_unsubscribe(&sync_subscriber);
    check(u_mbus_publish(U_MBUS_CHN_1, &second_payload) == 0 &&
          u_mbus_publish(U_MBUS_CHN_3, &second_payload) == 0 &&
          sync_state.calls == 2 && second_state.calls == 2,
          "unsubscribe listener from all channels");
    u_mbus_unsubscribe(&second_subscriber);
    u_mbus_unsubscribe(&async_subscriber);

    if (failures == 0) {
        puts("mbus tests passed");
        return 0;
    }

    printf("mbus tests failed: %u check(s)\n", failures);
    return 1;
}
