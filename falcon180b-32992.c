//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10

typedef struct {
    char name[50];
    bool isOn;
} Device;

void addDevice(Device* devices, int numDevices, char* name) {
    for (int i = 0; i < numDevices; i++) {
        if (devices[i].isOn == false) {
            strcpy(devices[i].name, name);
            devices[i].isOn = true;
            return;
        }
    }
    printf("Error: Maximum number of devices reached.\n");
}

void removeDevice(Device* devices, int numDevices, char* name) {
    for (int i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].isOn = false;
            return;
        }
    }
    printf("Error: Device not found.\n");
}

void toggleDevice(Device* devices, int numDevices, char* name) {
    for (int i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].isOn =!devices[i].isOn;
            return;
        }
    }
    printf("Error: Device not found.\n");
}

void printDevices(Device* devices, int numDevices) {
    printf("------------------------\n");
    for (int i = 0; i < numDevices; i++) {
        if (devices[i].isOn) {
            printf("%s: On\n", devices[i].name);
        } else {
            printf("%s: Off\n", devices[i].name);
        }
    }
    printf("------------------------\n");
}

int main() {
    Device devices[MAX_DEVICES];
    int numDevices = 0;

    addDevice(devices, numDevices, "Living Room Lamp");
    addDevice(devices, numDevices, "Bedroom Fan");
    addDevice(devices, numDevices, "Kitchen Light");

    printDevices(devices, numDevices);

    toggleDevice(devices, numDevices, "Living Room Lamp");
    toggleDevice(devices, numDevices, "Bedroom Fan");

    printDevices(devices, numDevices);

    removeDevice(devices, numDevices, "Kitchen Light");

    printDevices(devices, numDevices);

    return 0;
}