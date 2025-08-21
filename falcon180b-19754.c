//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10

typedef struct {
    char name[50];
    bool isOn;
} Device;

Device devices[MAX_DEVICES];
int numDevices = 0;

void addDevice(char* name) {
    if (numDevices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }
    strcpy(devices[numDevices].name, name);
    devices[numDevices].isOn = false;
    numDevices++;
}

void removeDevice(int index) {
    if (index >= numDevices) {
        printf("Error: Device not found.\n");
        return;
    }
    numDevices--;
    for (int i = index; i < numDevices; i++) {
        strcpy(devices[i].name, devices[i+1].name);
        devices[i].isOn = devices[i+1].isOn;
    }
}

void toggleDevice(char* name) {
    for (int i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].isOn =!devices[i].isOn;
            printf("%s %s.\n", name, devices[i].isOn? "turned on" : "turned off");
            break;
        }
    }
}

void printDevices() {
    printf("Devices:\n");
    for (int i = 0; i < numDevices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].isOn? "on" : "off");
    }
}

int main() {
    addDevice("Living Room Lamp");
    addDevice("Bedroom Lamp");
    printDevices();
    toggleDevice("Living Room Lamp");
    toggleDevice("Bedroom Lamp");
    printDevices();
    removeDevice(0);
    printDevices();
    return 0;
}