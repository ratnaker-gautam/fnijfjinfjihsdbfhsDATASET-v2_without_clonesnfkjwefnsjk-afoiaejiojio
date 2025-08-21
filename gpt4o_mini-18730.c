//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 50

typedef enum {
    OFF,
    ON
} DeviceState;

typedef struct {
    char name[NAME_LENGTH];
    DeviceState state;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void initializeDevices() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].name[0] = '\0';
        devices[i].state = OFF;
    }
}

void addDevice(const char *name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, NAME_LENGTH);
        devices[deviceCount].state = OFF; // initialize device to OFF state
        deviceCount++;
        printf("Device '%s' added successfully!\n", name);
    } else {
        printf("Device limit reached! Cannot add more devices.\n");
    }
}

void toggleDevice(const char *name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == OFF) ? ON : OFF;
            printf("Device '%s' is now %s.\n", devices[i].name, (devices[i].state == ON) ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found!\n", name);
}

void showDevices() {
    printf("=== Smart Home Devices ===\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%s: %s\n", devices[i].name, (devices[i].state == ON) ? "ON" : "OFF");
    }
    printf("==========================\n");
}

void commandLoop() {
    char command[100];
    char name[NAME_LENGTH];

    while (1) {
        printf("Enter a command (add, toggle, show, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // remove newline character

        if (strcmp(command, "add") == 0) {
            printf("Enter device name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0; // remove newline character
            addDevice(name);
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter device name to toggle: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0; // remove newline character
            toggleDevice(name);
        } else if (strcmp(command, "show") == 0) {
            showDevices();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the smart home automation system.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    initializeDevices();
    commandLoop();
    return 0;
}