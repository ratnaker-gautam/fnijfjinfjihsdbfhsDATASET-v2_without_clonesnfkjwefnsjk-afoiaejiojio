//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10

typedef struct {
    char name[30];
    int status; // 0 for off, 1 for on
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strcpy(devices[deviceCount].name, name);
        devices[deviceCount].status = 0; // Initially off
        deviceCount++;
        printf("Device %s added!\n", name);
    } else {
        printf("Device limit reached!\n");
    }
}

void toggleDevice(const char* name) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status;
            printf("Device %s is now %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

void listDevices() {
    printf("=== List of Devices ===\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
    printf("========================\n");
}

void controlLight() {
    char command[10];
    printf("Control your light (on/off): ");
    scanf("%s", command);
    if (strcmp(command, "on") == 0) {
        toggleDevice("Living Room Light");
    } else if (strcmp(command, "off") == 0) {
        toggleDevice("Living Room Light");
    } else {
        printf("Invalid command!\n");
    }
}

void controlThermostat() {
    int temperature;
    printf("Set the thermostat temperature: ");
    scanf("%d", &temperature);
    printf("Thermostat set to %d degrees.\n", temperature);
}

void controlSecurityCamera() {
    char command[10];
    printf("Security camera (start/stop): ");
    scanf("%s", command);
    if (strcmp(command, "start") == 0) {
        printf("Security camera started recording.\n");
    } else if (strcmp(command, "stop") == 0) {
        printf("Security camera stopped recording.\n");
    } else {
        printf("Invalid command!\n");
    }
}

void runSmartHomeSystem() {
    int choice;
    while (1) {
        printf("\n=== Smart Home Automation System ===\n");
        printf("1. Add Device\n");
        printf("2. Toggle Device\n");
        printf("3. List Devices\n");
        printf("4. Control Light\n");
        printf("5. Control Thermostat\n");
        printf("6. Control Security Camera\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char deviceName[30];
                printf("Enter device name: ");
                scanf("%s", deviceName);
                addDevice(deviceName);
                break;
            }
            case 2: {
                char deviceName[30];
                printf("Enter device name to toggle: ");
                scanf("%s", deviceName);
                toggleDevice(deviceName);
                break;
            }
            case 3:
                listDevices();
                break;
            case 4:
                controlLight();
                break;
            case 5:
                controlThermostat();
                break;
            case 6:
                controlSecurityCamera();
                break;
            case 0:
                printf("Exiting system...\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
}

int main() {
    printf("Welcome to Smart Home Automation!\n");
    
    // Adding default devices
    addDevice("Living Room Light");
    addDevice("Kitchen Light");
    addDevice("Bedroom Light");
    addDevice("Security Camera");

    runSmartHomeSystem();

    return 0;
}