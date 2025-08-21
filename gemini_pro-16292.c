//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int type; // 0 for light, 1 for thermostat, 2 for door lock
    int state; // 0 for off, 1 for on, 2 for locked
} smart_device;

smart_device devices[MAX_DEVICES];
int num_devices = 0;

void add_device(char *name, int type, int state) {
    if (num_devices == MAX_DEVICES) {
        printf("Error: maximum number of devices reached.\n");
        return;
    }

    strcpy(devices[num_devices].name, name);
    devices[num_devices].type = type;
    devices[num_devices].state = state;
    num_devices++;
}

void print_devices() {
    for (int i = 0; i < num_devices; i++) {
        printf("%s: ", devices[i].name);
        switch (devices[i].type) {
            case 0:
                printf("light");
                break;
            case 1:
                printf("thermostat");
                break;
            case 2:
                printf("door lock");
                break;
        }
        printf(", ");
        switch (devices[i].state) {
            case 0:
                printf("off");
                break;
            case 1:
                printf("on");
                break;
            case 2:
                printf("locked");
                break;
        }
        printf("\n");
    }
}

void change_device_state(char *name, int state) {
    for (int i = 0; i < num_devices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = state;
            return;
        }
    }

    printf("Error: device not found.\n");
}

int main() {
    // Add some devices to the list
    add_device("Living Room Light", 0, 0);
    add_device("Kitchen Thermostat", 1, 20);
    add_device("Front Door Lock", 2, 0);

    // Print the list of devices
    printf("Current devices:\n");
    print_devices();

    // Change the state of a device
    change_device_state("Living Room Light", 1);

    // Print the updated list of devices
    printf("\nUpdated devices:\n");
    print_devices();

    return 0;
}