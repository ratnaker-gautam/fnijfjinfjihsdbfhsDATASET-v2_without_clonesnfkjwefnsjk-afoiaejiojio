//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_NAME_LEN 20

typedef enum { OFF, ON } State;

typedef struct {
    char name[MAX_NAME_LEN];
    State state;
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strcpy(devices[deviceCount].name, name);
        devices[deviceCount].state = OFF;
        deviceCount++;
        printf("Device '%s' added.\n", name);
    } else {
        printf("Device limit reached. Cannot add more devices.\n");
    }
}

void toggleDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == OFF) ? ON : OFF;
            printf("Device '%s' is now %s.\n", name, devices[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void showDevices() {
    printf("---- Devices List ----\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
    printf("-----------------------\n");
}

void userInput() {
    char command[50];
    char deviceName[MAX_NAME_LEN];

    while (1) {
        printf("\nEnter a command (add, toggle, show, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "add") == 0) {
            printf("Enter device name: ");
            fgets(deviceName, sizeof(deviceName), stdin);
            deviceName[strcspn(deviceName, "\n")] = 0; // Remove newline character
            addDevice(deviceName);
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter device name to toggle: ");
            fgets(deviceName, sizeof(deviceName), stdin);
            deviceName[strcspn(deviceName, "\n")] = 0; // Remove newline character
            toggleDevice(deviceName);
        } else if (strcmp(command, "show") == 0) {
            showDevices();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the smart home automation system.\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Smart Home Automation System!\n");
    userInput();
    return 0;
}