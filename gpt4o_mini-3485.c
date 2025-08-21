//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 30

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[NAME_LENGTH];
    State state;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void initializeDevices() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        snprintf(devices[i].name, NAME_LENGTH, "Device_%d", i + 1);
        devices[i].state = OFF;
    }
}

void displayDevices() {
    printf("\n--- Smart Home Device Status ---\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
    printf("--------------------------------\n");
}

void toggleDevice(int deviceIndex) {
    if (deviceIndex >= 0 && deviceIndex < deviceCount) {
        devices[deviceIndex].state = (devices[deviceIndex].state == ON) ? OFF : ON;
        printf("%s is now %s.\n", devices[deviceIndex].name, devices[deviceIndex].state == ON ? "ON" : "OFF");
    } else {
        printf("Invalid device index.\n");
    }
}

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, NAME_LENGTH);
        devices[deviceCount].state = OFF;
        deviceCount++;
        printf("Added %s to the smart home.\n", name);
    } else {
        printf("Cannot add more devices. Limit reached!\n");
    }
}

void removeDevice(int deviceIndex) {
    if (deviceIndex >= 0 && deviceIndex < deviceCount) {
        printf("Removing %s from the smart home.\n", devices[deviceIndex].name);
        for (int i = deviceIndex; i < deviceCount - 1; i++) {
            devices[i] = devices[i + 1];
        }
        deviceCount--;
    } else {
        printf("Invalid device index.\n");
    }
}

void scheduleDevice(int deviceIndex, int seconds) {
    if (deviceIndex >= 0 && deviceIndex < deviceCount) {
        printf("Scheduling %s to turn ON after %d seconds...\n", devices[deviceIndex].name, seconds);
        sleep(seconds);
        toggleDevice(deviceIndex);
    } else {
        printf("Invalid device index.\n");
    }
}

void commandHandler() {
    char command[100];
    while (1) {
        printf("Enter command (ADD, REMOVE, TOGGLE, STATUS, SCHEDULE, EXIT): ");
        scanf("%s", command);

        if (strcmp(command, "ADD") == 0) {
            char deviceName[NAME_LENGTH];
            printf("Enter device name: ");
            scanf("%s", deviceName);
            addDevice(deviceName);
        } else if (strcmp(command, "REMOVE") == 0) {
            int index;
            printf("Enter device index to remove: ");
            scanf("%d", &index);
            removeDevice(index - 1); // Convert to zero-based index
        } else if (strcmp(command, "TOGGLE") == 0) {
            int index;
            printf("Enter device index to toggle: ");
            scanf("%d", &index);
            toggleDevice(index - 1); // Convert to zero-based index
        } else if (strcmp(command, "STATUS") == 0) {
            displayDevices();
        } else if (strcmp(command, "SCHEDULE") == 0) {
            int index, seconds;
            printf("Enter device index to schedule: ");
            scanf("%d", &index);
            printf("Enter seconds to wait before toggling: ");
            scanf("%d", &seconds);
            scheduleDevice(index - 1, seconds); // Convert to zero-based index
        } else if (strcmp(command, "EXIT") == 0) {
            printf("Exiting smart home automation system...\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    initializeDevices();
    commandHandler();
    return 0;
}