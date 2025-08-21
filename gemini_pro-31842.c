//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: puzzling
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    STATE_OFF,
    STATE_ON
} state_t;

typedef struct {
    char *name;
    uint8_t id;
    state_t state;
} device_t;

static device_t devices[] = {
    { .name = "Light 1", .id = 1, .state = STATE_OFF },
    { .name = "Light 2", .id = 2, .state = STATE_OFF },
    { .name = "Light 3", .id = 3, .state = STATE_OFF },
    { .name = "Light 4", .id = 4, .state = STATE_OFF },
    { .name = "Light 5", .id = 5, .state = STATE_OFF }
};

static const size_t num_devices = sizeof(devices) / sizeof(devices[0]);

static void print_device_status(void)
{
    for (size_t i = 0; i < num_devices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state == STATE_OFF ? "Off" : "On");
    }
}

static void set_device_state(uint8_t id, state_t state)
{
    for (size_t i = 0; i < num_devices; i++) {
        if (devices[i].id == id) {
            devices[i].state = state;
            break;
        }
    }
}

int main(void)
{
    // Initialize the smart home system
    print_device_status();

    // Turn on light 2
    set_device_state(2, STATE_ON);

    // Turn off light 4
    set_device_state(4, STATE_OFF);

    // Print the new device status
    print_device_status();

    return 0;
}