//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_DEVICES 100
#define DEVICE_NAME_LENGTH 50

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    int status; // 0 for OFF, 1 for ON
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char *name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, DEVICE_NAME_LENGTH);
        devices[deviceCount].status = 0; // Initially OFF
        deviceCount++;
        printf("A new device has been added: %s\n", name);
    } else {
        printf("Cannot add more devices. Maximum limit reached.\n");
    }
}

void toggleDevice(const char *name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status;
            printf("The device '%s' is now turned %s.\n", devices[i].name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void listDevices() {
    printf("List of all smart devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("- %s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
}

void simulateIntruderAlert() {
    printf("Intruder alert! Activating security protocols...\n");
    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].status == 1) {
            printf("Turning off %s to ensure security...\n", devices[i].name);
            devices[i].status = 0;
        }
    }
    printf("All devices have been secured. The game is afoot!\n");
}

void printTime() {
    time_t currentTime;
    char* c_time_string;

    // Get the current time
    currentTime = time(NULL);

    // Convert to local time format
    c_time_string = ctime(&currentTime);

    printf("The current time is: %s\n", c_time_string);
}

void scheduleDevice(const char *name, int seconds) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            printf("Scheduling device '%s' to turn ON in %d seconds...\n", devices[i].name, seconds);
            sleep(seconds);
            devices[i].status = 1; // Turn ON after delay
            printf("The device '%s' is now turned ON.\n", devices[i].name);
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

int main() {
    printf("Welcome to the Sherlock Holmes Smart Home Automation System!\n");

    addDevice("Living Room Light");
    addDevice("Kitchen Light");
    addDevice("Garage Door");
    addDevice("Security Camera");

    listDevices();

    toggleDevice("Living Room Light");
    toggleDevice("Kitchen Light");
    toggleDevice("Living Room Light");

    printTime();

    scheduleDevice("Garage Door", 5);
    
    simulateIntruderAlert();

    listDevices();

    return 0;
}