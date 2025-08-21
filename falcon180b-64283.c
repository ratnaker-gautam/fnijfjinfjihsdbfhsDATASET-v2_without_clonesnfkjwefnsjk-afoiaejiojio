//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define MAX_NAME_LEN 32

typedef struct {
    char name[MAX_NAME_LEN];
    bool isOn;
} Device;

Device devices[MAX_DEVICES];
int numDevices;

void addDevice(char* name) {
    if (numDevices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached\n");
        return;
    }
    strcpy(devices[numDevices].name, name);
    devices[numDevices].isOn = false;
    numDevices++;
}

void removeDevice(char* name) {
    int i;
    for (i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            numDevices--;
            memmove(&devices[i], &devices[i+1], sizeof(Device) * (numDevices - i));
            return;
        }
    }
    printf("Error: Device not found\n");
}

void toggleDevice(char* name) {
    int i;
    for (i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].isOn =!devices[i].isOn;
            return;
        }
    }
    printf("Error: Device not found\n");
}

void printDevices() {
    int i;
    for (i = 0; i < numDevices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].isOn? "On" : "Off");
    }
}

int main() {
    addDevice("Living Room Lamp");
    addDevice("Bedroom Lamp");
    toggleDevice("Living Room Lamp");
    printDevices();
    removeDevice("Bedroom Lamp");
    printDevices();
    return 0;
}