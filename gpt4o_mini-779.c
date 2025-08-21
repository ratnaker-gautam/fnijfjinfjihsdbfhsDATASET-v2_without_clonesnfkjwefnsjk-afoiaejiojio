//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 25

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[MAX_NAME_LENGTH];
    State state;
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, MAX_NAME_LENGTH);
        devices[deviceCount].state = OFF;
        deviceCount++;
    } else {
        printf("Device limit reached. Cannot add more devices.\n");
    }
}

void listDevices() {
    printf("\n--- Device List ---\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%d: %s - %s\n", i + 1, devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
    printf("-------------------\n");
}

void toggleDevice(int deviceIndex) {
    if (deviceIndex < 0 || deviceIndex >= deviceCount) {
        printf("Invalid device index.\n");
        return;
    }
    devices[deviceIndex].state = (devices[deviceIndex].state == OFF) ? ON : OFF;
    printf("%s is now %s.\n", devices[deviceIndex].name, devices[deviceIndex].state == ON ? "ON" : "OFF");
}

void turnOnDevice(int deviceIndex) {
    if (deviceIndex < 0 || deviceIndex >= deviceCount) {
        printf("Invalid device index.\n");
        return;
    }
    devices[deviceIndex].state = ON;
    printf("%s is now ON.\n", devices[deviceIndex].name);
}

void turnOffDevice(int deviceIndex) {
    if (deviceIndex < 0 || deviceIndex >= deviceCount) {
        printf("Invalid device index.\n");
        return;
    }
    devices[deviceIndex].state = OFF;
    printf("%s is now OFF.\n", devices[deviceIndex].name);
}

void controlDevice(int deviceIndex) {
    int choice;
    printf("\n--- Control %s ---\n1. Toggle\n2. Turn ON\n3. Turn OFF\nChoose an option: ", devices[deviceIndex].name);
    scanf("%d", &choice);
    switch (choice) {
        case 1:
            toggleDevice(deviceIndex);
            break;
        case 2:
            turnOnDevice(deviceIndex);
            break;
        case 3:
            turnOffDevice(deviceIndex);
            break;
        default:
            printf("Invalid option.\n");
    }
}

int main() {
    int running = 1;
    int choice, deviceIndex;

    // Initializing devices
    addDevice("Living Room Light");
    addDevice("Kitchen Light");
    addDevice("Garage Door");
    addDevice("Thermostat");
    addDevice("Home Theater System");

    while (running) {
        printf("\n--- Smart Home Automation ---\n");
        printf("1. List Devices\n");
        printf("2. Control Device\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                listDevices();
                break;
            case 2:
                listDevices();
                printf("Choose a device number to control (1 to %d): ", deviceCount);
                scanf("%d", &deviceIndex);
                controlDevice(deviceIndex - 1);  // to match array index
                break;
            case 3:
                running = 0;
                printf("Exiting the Smart Home Automation System.\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
        sleep(1); // Simulate the time taken for processing
    }

    return 0;
}