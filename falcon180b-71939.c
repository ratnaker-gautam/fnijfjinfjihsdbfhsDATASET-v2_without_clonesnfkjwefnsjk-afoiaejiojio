//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct {
    char name[50];
    int on_off;
} Device;

void add_device(Device *devices, int num_devices, char *name) {
    int i;
    for (i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            printf("Device %s already exists.\n", name);
            return;
        }
    }
    strcpy(devices[num_devices].name, name);
    devices[num_devices].on_off = 0;
    num_devices++;
}

void remove_device(Device *devices, int num_devices, char *name) {
    int i;
    for (i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            memmove(&devices[i], &devices[i + 1], sizeof(Device) * (num_devices - i - 1));
            num_devices--;
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void toggle_device(Device *devices, int num_devices, char *name) {
    int i;
    for (i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].on_off ^= 1;
            printf("Device %s %s.\n", name, devices[i].on_off? "turned on" : "turned off");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void list_devices(Device *devices, int num_devices) {
    printf("Devices:\n");
    for (int i = 0; i < num_devices; i++) {
        printf("%s - %s\n", devices[i].name, devices[i].on_off? "On" : "Off");
    }
}

int main() {
    Device devices[MAX_DEVICES];
    int num_devices = 0;

    add_device(devices, num_devices, "Living Room Lamp");
    add_device(devices, num_devices, "Bedroom Lamp");
    add_device(devices, num_devices, "Kitchen Light");

    list_devices(devices, num_devices);

    toggle_device(devices, num_devices, "Living Room Lamp");

    list_devices(devices, num_devices);

    remove_device(devices, num_devices, "Bedroom Lamp");

    list_devices(devices, num_devices);

    return 0;
}