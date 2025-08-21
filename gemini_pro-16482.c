//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct {
    char name[32];
    int type;
    int state;
} device;

device devices[MAX_DEVICES];
int num_devices = 0;

void add_device(char *name, int type) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Too many devices!\n");
        return;
    }

    strcpy(devices[num_devices].name, name);
    devices[num_devices].type = type;
    devices[num_devices].state = 0;

    num_devices++;
}

void list_devices() {
    for (int i = 0; i < num_devices; i++) {
        printf("%s (%d): ", devices[i].name, devices[i].type);
        switch (devices[i].state) {
            case 0:
                printf("Off\n");
                break;
            case 1:
                printf("On\n");
                break;
            default:
                printf("Unknown state\n");
                break;
        }
    }
}

void set_device_state(char *name, int state) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = state;
            printf("Device %s set to state %d\n", name, state);
            return;
        }
    }

    printf("Error: Device %s not found!\n", name);
}

int main() {
    add_device("Light 1", 1);
    add_device("Light 2", 1);
    add_device("Thermostat", 2);

    list_devices();

    set_device_state("Light 1", 1);
    set_device_state("Thermostat", 20);

    list_devices();

    return 0;
}