//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    bool isOn;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char *name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, MAX_NAME_LENGTH);
        devices[deviceCount].isOn = false;
        deviceCount++;
        printf("Device '%s' added successfully!\n", name);
    } else {
        printf("Cannot add device: Maximum device limit reached.\n");
    }
}

void toggleDevice(const char *name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].isOn = !devices[i].isOn;
            printf("Device '%s' is now %s.\n", devices[i].name, devices[i].isOn ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void listDevices() {
    printf("List of Smart Devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf(" - %s: %s\n", devices[i].name, devices[i].isOn ? "ON" : "OFF");
    }
}

void scheduleDevice(const char *name, int hoursLater) {
    time_t currentTime = time(NULL);
    struct tm *localTime = localtime(&currentTime);
    
    if (hoursLater < 1 || hoursLater > 24) {
        printf("Invalid hours. Please enter a value between 1 and 24.\n");
        return;
    }

    localTime->tm_hour += hoursLater;

    mktime(localTime); // Normalize time structure
    printf("Scheduling '%s' to turn %s in %d hours. New Time: %d:%02d:%02d\n",
           name, "ON", hoursLater, localTime->tm_hour, localTime->tm_min, localTime->tm_sec);
}

void greetUser() {
    printf("Welcome to your curious Smart Home Automation System!\n");
}

int main() {
    greetUser();

    addDevice("Living Room Light");
    addDevice("Thermostat");
    addDevice("Security Camera");
    addDevice("Smart Plug");

    listDevices();

    // Toggle some devices
    toggleDevice("Living Room Light");
    toggleDevice("Thermostat");
    listDevices();

    // A curious scheduling example
    scheduleDevice("Security Camera", 2); // Schedule to turn ON in 2 hours

    // Turn off the devices after some time
    toggleDevice("Living Room Light");
    toggleDevice("Thermostat");
    listDevices();

    // Toggle a non-existent device to test error handling
    toggleDevice("Non-existent Device");

    return 0;
}