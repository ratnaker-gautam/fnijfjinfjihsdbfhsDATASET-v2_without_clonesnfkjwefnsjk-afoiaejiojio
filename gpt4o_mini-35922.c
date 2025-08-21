//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef enum {
    OFF,
    ON
} DeviceState;

typedef struct {
    char name[20];
    DeviceState state;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, 20);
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
            printf("Device '%s' is now %s.\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void displayDevices() {
    printf("\n--- Smart Home Devices ---\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("Device: %s, State: %s\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
    printf("--------------------------\n");
}

void turnAllOn() {
    for (int i = 0; i < deviceCount; i++) {
        devices[i].state = ON;
    }
    printf("All devices are now ON.\n");
}

void turnAllOff() {
    for (int i = 0; i < deviceCount; i++) {
        devices[i].state = OFF;
    }
    printf("All devices are now OFF.\n");
}

int main() {
    int choice;
    char deviceName[20];

    // Adding initial devices
    addDevice("Living Room Light");
    addDevice("Kitchen Light");
    addDevice("Thermostat");
    addDevice("Front Door Lock");

    while (1) {
        printf("\n--- Smart Home Automation Menu ---\n");
        printf("1. Toggle Device\n");
        printf("2. Display Devices\n");
        printf("3. Turn All On\n");
        printf("4. Turn All Off\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // clear the newline character from the buffer

        switch (choice) {
            case 1:
                printf("Enter device name to toggle: ");
                fgets(deviceName, sizeof(deviceName), stdin);
                deviceName[strcspn(deviceName, "\n")] = 0; // remove newline
                toggleDevice(deviceName);
                break;
            case 2:
                displayDevices();
                break;
            case 3:
                turnAllOn();
                break;
            case 4:
                turnAllOff();
                break;
            case 5:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}