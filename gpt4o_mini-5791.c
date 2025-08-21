//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 50

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    int status; // 0: off, 1: on
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} SmartHome;

void initializeSmartHome(SmartHome *home) {
    home->device_count = 0;
}

void addDevice(SmartHome *home, const char *device_name) {
    if (home->device_count < MAX_DEVICES) {
        strncpy(home->devices[home->device_count].name, device_name, DEVICE_NAME_LENGTH);
        home->devices[home->device_count].status = 0; // Initially off
        home->device_count++;
        printf("Device '%s' added.\n", device_name);
    } else {
        printf("Cannot add more devices. Maximum limit reached.\n");
    }
}

void toggleDevice(SmartHome *home, const char *device_name) {
    for (int i = 0; i < home->device_count; i++) {
        if (strcmp(home->devices[i].name, device_name) == 0) {
            home->devices[i].status = !home->devices[i].status; // Toggle status
            printf("Device '%s' is now %s.\n", device_name, home->devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", device_name);
}

void displayDevices(SmartHome *home) {
    printf("Smart Home Devices:\n");
    for (int i = 0; i < home->device_count; i++) {
        printf("%s: %s\n", home->devices[i].name, home->devices[i].status ? "ON" : "OFF");
    }
}

void controlHome(SmartHome *home) {
    char command[100];
    
    while (1) {
        printf("Enter command (add, toggle, list, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "add") == 0) {
            char device_name[DEVICE_NAME_LENGTH];
            printf("Enter device name to add: ");
            fgets(device_name, sizeof(device_name), stdin);
            device_name[strcspn(device_name, "\n")] = 0; // Remove newline character
            addDevice(home, device_name);
        } else if (strcmp(command, "toggle") == 0) {
            char device_name[DEVICE_NAME_LENGTH];
            printf("Enter device name to toggle: ");
            fgets(device_name, sizeof(device_name), stdin);
            device_name[strcspn(device_name, "\n")] = 0; // Remove newline character
            toggleDevice(home, device_name);
        } else if (strcmp(command, "list") == 0) {
            displayDevices(home);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting home automation system.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    SmartHome myHome;
    initializeSmartHome(&myHome);
    
    controlHome(&myHome);
    
    return 0;
}