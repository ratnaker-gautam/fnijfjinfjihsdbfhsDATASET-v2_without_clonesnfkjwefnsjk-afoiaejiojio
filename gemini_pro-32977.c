//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10

typedef struct device {
    char name[32];
    bool state;
} device_t;

device_t devices[MAX_DEVICES];
int num_devices = 0;

void add_device(char *name) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }

    strcpy(devices[num_devices].name, name);
    devices[num_devices].state = false;
    num_devices++;
}

void remove_device(char *name) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            for (int j = i; j < num_devices - 1; j++) {
                devices[j] = devices[j + 1];
            }
            num_devices--;
            return;
        }
    }

    printf("Error: Device not found.\n");
}

void toggle_device(char *name) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = !devices[i].state;
            return;
        }
    }

    printf("Error: Device not found.\n");
}

void print_devices() {
    printf("Devices:\n");
    for (int i = 0; i < num_devices; i++) {
        printf("  - %s (%s)\n", devices[i].name, devices[i].state ? "on" : "off");
    }
}

int main() {
    add_device("Light 1");
    add_device("Light 2");
    add_device("Fan");

    print_devices();

    toggle_device("Light 1");
    toggle_device("Fan");

    print_devices();

    remove_device("Light 2");

    print_devices();

    return 0;
}