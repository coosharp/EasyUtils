#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "u_i2c.h"

struct mock_bus {
    uint8_t sda;
    uint8_t scl;
    uint8_t read_sda;
    unsigned int scl_rising_edges;
};

static unsigned int failures;

static void check(int passed, const char *name)
{
    printf("[%s] %s\n", passed ? "PASS" : "FAIL", name);
    if (!passed) {
        failures++;
    }
}

static void write_sda(uint8_t level, void *user_data)
{
    ((struct mock_bus *)user_data)->sda = level;
}

static void write_scl(uint8_t level, void *user_data)
{
    struct mock_bus *bus = (struct mock_bus *)user_data;
    if (level && !bus->scl) {
        bus->scl_rising_edges++;
    }
    bus->scl = level;
}

static uint8_t read_sda(void *user_data)
{
    return ((struct mock_bus *)user_data)->read_sda;
}

static uint8_t read_scl(void *user_data)
{
    return ((struct mock_bus *)user_data)->scl;
}

static void delay_us(uint32_t num)
{
    (void)num;
}

int main(void)
{
    static const struct u_i2c_io io = {
        write_sda, write_scl, read_sda, read_scl, delay_us
    };
    static const struct {
        enum u_i2c_speed speed;
        uint8_t low;
        uint8_t high;
    } speeds[] = {
        {U_I2C_SPEED_100K, 5, 4},
        {U_I2C_SPEED_200K, 3, 3},
        {U_I2C_SPEED_400K, 1, 1}
    };
    struct u_i2c i2c;
    struct mock_bus bus;
    unsigned int i;

    for (i = 0; i < sizeof(speeds) / sizeof(speeds[0]); i++) {
        memset(&bus, 0, sizeof(bus));
        bus.sda = bus.scl = bus.read_sda = 1;
        u_i2c_init(&i2c, &io, &bus, speeds[i].speed);

        check(i2c.io == &io && i2c.user_data == &bus,
              "initialize I2C callbacks and context");
        check(i2c.delays[0] == speeds[i].low &&
              i2c.delays[1] == speeds[i].high,
              "configure speed delays");
        check(u_i2c_recover_bus(&i2c) == 0 &&
              bus.scl_rising_edges >= 9,
              "recover bus and clock SCL");
    }

    memset(&bus, 0, sizeof(bus));
    bus.sda = bus.scl = 1;
    u_i2c_init(&i2c, &io, &bus, U_I2C_SPEED_100K);
    check(u_i2c_recover_bus(&i2c) == -1, "report failed bus recovery");

    if (failures == 0) {
        puts("i2c tests passed");
        return 0;
    }

    printf("i2c tests failed: %u check(s)\n", failures);
    return 1;
}
