//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_DEVICES 10

typedef struct {
    char name[32];
    bool is_on;
} device_t;

device_t devices[MAX_DEVICES];

int num_devices = 0;

void add_device(char* name) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }

    strcpy(devices[num_devices].name, name);
    devices[num_devices].is_on = false;

    num_devices++;
}

void remove_device(int index) {
    if (index >= num_devices || index < 0) {
        printf("Error: Invalid device index.\n");
        return;
    }

    num_devices--;

    for (int i = index; i < num_devices; i++) {
        strcpy(devices[i].name, devices[i+1].name);
        devices[i].is_on = devices[i+1].is_on;
    }
}

void toggle_device(int index) {
    if (index >= num_devices || index < 0) {
        printf("Error: Invalid device index.\n");
        return;
    }

    devices[index].is_on =!devices[index].is_on;
}

void print_devices() {
    printf("Devices:\n");

    for (int i = 0; i < num_devices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].is_on? "On" : "Off");
    }
}

int main() {
    add_device("Living Room Lamp");
    add_device("Bedroom Lamp");
    add_device("Kitchen Light");

    print_devices();

    toggle_device(0);

    print_devices();

    remove_device(2);

    print_devices();

    return 0;
}