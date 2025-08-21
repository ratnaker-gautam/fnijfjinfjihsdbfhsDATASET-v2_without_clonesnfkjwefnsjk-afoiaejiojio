//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DEVICES 10

typedef struct {
    char *name;
    bool state;
} device_t;

device_t devices[MAX_DEVICES];

void add_device(char *name) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].name == NULL) {
            devices[i].name = strdup(name);
            devices[i].state = false;
            break;
        }
    }
}

void remove_device(char *name) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].name != NULL && strcmp(devices[i].name, name) == 0) {
            free(devices[i].name);
            devices[i].name = NULL;
            devices[i].state = false;
            break;
        }
    }
}

void toggle_device(char *name) {
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].name != NULL && strcmp(devices[i].name, name) == 0) {
            devices[i].state = !devices[i].state;
            break;
        }
    }
}

void print_devices() {
    printf("Devices:\n");
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].name != NULL) {
            printf("  %s: %s\n", devices[i].name, devices[i].state ? "ON" : "OFF");
        }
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