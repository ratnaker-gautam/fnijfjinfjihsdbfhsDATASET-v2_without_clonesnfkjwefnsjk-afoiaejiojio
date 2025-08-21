//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 5
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int status; // 0 for off, 1 for on
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, NAME_LENGTH);
        devices[deviceCount].status = 0; // Device starts off
        deviceCount++;
        printf("Device '%s' added to the smart home.\n", name);
    } else {
        printf("Cannot add more devices. Max limit reached.\n");
    }
}

void toggleDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status; // Toggle status
            printf("Device '%s' is now %s.\n", name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void statusReport() {
    printf("\n--- Smart Home Device Status Report ---\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("Device: %s | Status: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
    printf("---------------------------------------\n");
}

void scheduleDevice(const char* name, int duration) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = 1; // Turn ON
            printf("Device '%s' scheduled to be ON for %d seconds.\n", name, duration);
            sleep(duration); // Simulate the duration
            devices[i].status = 0; // Turn OFF after duration
            printf("Device '%s' is now OFF after scheduled duration.\n", name);
            return;
        }
    }
    printf("Device '%s' not found for scheduling.\n", name);
}

void voiceCommand(const char* command) {
    if (strstr(command, "turn on") != NULL) {
        char deviceName[NAME_LENGTH];
        sscanf(command, "turn on %s", deviceName);
        toggleDevice(deviceName);
    } else if (strstr(command, "turn off") != NULL) {
        char deviceName[NAME_LENGTH];
        sscanf(command, "turn off %s", deviceName);
        toggleDevice(deviceName);
    } else if (strstr(command, "status") != NULL) {
        statusReport();
    } else if (strstr(command, "schedule") != NULL) {
        char deviceName[NAME_LENGTH];
        int duration;
        sscanf(command, "schedule %s %d", deviceName, &duration);
        scheduleDevice(deviceName, duration);
    } else {
        printf("Command not recognized.\n");
    }
}

int main() {
    printf("Welcome to the Futuristic Smart Home Automation System!\n");

    // Adding devices to the smart home
    addDevice("LivingRoomLight");
    addDevice("KitchenWaterHeater");
    addDevice("BedroomAC");
    addDevice("GarageDoor");
    addDevice("HomeSecurityCamera");

    // Simulating user commands (this could be replaced with real input in future)
    voiceCommand("turn on LivingRoomLight");
    voiceCommand("turn off KitchenWaterHeater");
    voiceCommand("status");
    voiceCommand("schedule BedroomAC 5");
    voiceCommand("turn on GarageDoor");
    voiceCommand("status");
    
    // Final status before exit
    statusReport();
    
    return 0;
}