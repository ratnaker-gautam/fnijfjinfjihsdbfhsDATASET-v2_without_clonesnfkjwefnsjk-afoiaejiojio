//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 20

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    bool isOn;
} SmartDevice;

void initializeDevices(SmartDevice devices[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(devices[i].name, DEVICE_NAME_LENGTH, "Device_%d", i + 1);
        devices[i].isOn = false;
    }
}

void printDeviceStatus(SmartDevice devices[], int count) {
    printf("\n--- Current Smart Device Status ---\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].isOn ? "On" : "Off");
    }
    printf("-----------------------------------\n");
}

void toggleDevice(SmartDevice *device) {
    device->isOn = !device->isOn;
    printf("Surprise! %s is now %s!\n", device->name, device->isOn ? "On" : "Off");
}

void simulateRandomEvent(SmartDevice devices[], int count) {
    int randomIndex = rand() % count;
    toggleDevice(&devices[randomIndex]);
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    
    SmartDevice smartDevices[MAX_DEVICES];
    initializeDevices(smartDevices, MAX_DEVICES);

    while (true) {
        printDeviceStatus(smartDevices, MAX_DEVICES);
        
        // Simulate a random device toggling event
        simulateRandomEvent(smartDevices, MAX_DEVICES);
        
        sleep(3);  // Wait for 3 seconds before next event
    }

    return 0;
}