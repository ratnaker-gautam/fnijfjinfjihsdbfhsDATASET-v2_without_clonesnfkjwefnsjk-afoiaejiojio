//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 32

typedef struct device {
    char name[MAX_NAME_LENGTH];
    int type;
    int state;
} device_t;

enum device_type {
    DEVICE_TYPE_LIGHT,
    DEVICE_TYPE_SWITCH,
    DEVICE_TYPE_SENSOR
};

enum device_state {
    DEVICE_STATE_ON,
    DEVICE_STATE_OFF
};

device_t devices[MAX_DEVICES];
int num_devices = 0;

void add_device(char *name, int type, int state) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached\n");
        return;
    }

    strcpy(devices[num_devices].name, name);
    devices[num_devices].type = type;
    devices[num_devices].state = state;
    num_devices++;
}

void print_devices() {
    for (int i = 0; i < num_devices; i++) {
        printf("Device %d: %s (type: %d, state: %d)\n", i, devices[i].name, devices[i].type, devices[i].state);
    }
}

void toggle_device(int index) {
    if (index < 0 || index >= num_devices) {
        printf("Error: Invalid device index\n");
        return;
    }

    devices[index].state = !devices[index].state;
}

int main() {
    add_device("Living Room Light", DEVICE_TYPE_LIGHT, DEVICE_STATE_ON);
    add_device("Kitchen Switch", DEVICE_TYPE_SWITCH, DEVICE_STATE_OFF);
    add_device("Bedroom Sensor", DEVICE_TYPE_SENSOR, DEVICE_STATE_ON);

    print_devices();

    toggle_device(1);

    print_devices();

    return 0;
}