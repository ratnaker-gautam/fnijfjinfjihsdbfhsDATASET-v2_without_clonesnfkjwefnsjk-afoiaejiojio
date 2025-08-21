//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10

typedef enum {
    DEVICE_LIGHT,
    DEVICE_FAN,
    DEVICE_THERMOSTAT,
    DEVICE_DOOR_LOCK,
    DEVICE_UNKNOWN
} DeviceType;

typedef struct {
    char name[50];
    DeviceType type;
    int status; // 0 = OFF, 1 = ON
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int deviceCount = 0;

void initializeDevices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].type = DEVICE_LIGHT;
    devices[0].status = 0;

    strcpy(devices[1].name, "Bedroom Fan");
    devices[1].type = DEVICE_FAN;
    devices[1].status = 0;

    strcpy(devices[2].name, "Office Thermostat");
    devices[2].type = DEVICE_THERMOSTAT;
    devices[2].status = 0;

    strcpy(devices[3].name, "Front Door Lock");
    devices[3].type = DEVICE_DOOR_LOCK;
    devices[3].status = 0;

    deviceCount = 4; // Total number of initialized devices
}

void printDeviceStatus() {
    printf("Current Status of Smart Home Devices:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%s - %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
}

void toggleDevice(const char* deviceName) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, deviceName) == 0) {
            devices[i].status = !devices[i].status; // Toggle status
            printf("%s is now %s.\n", devices[i].name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", deviceName);
}

void setThermostat(int temperature) {
    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].type == DEVICE_THERMOSTAT) {
            printf("Thermostat set to %d degrees.\n", temperature);
            return;
        }
    }
    printf("Thermostat not found!\n");
}

void lockDoor() {
    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].type == DEVICE_DOOR_LOCK) {
            devices[i].status = 1; // Lock the door
            printf("Door is locked.\n");
            return;
        }
    }
    printf("Door lock not found!\n");
}

void unlockDoor() {
    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].type == DEVICE_DOOR_LOCK) {
            devices[i].status = 0; // Unlock the door
            printf("Door is unlocked.\n");
            return;
        }
    }
    printf("Door lock not found!\n");
}

int main() {
    initializeDevices();
    printDeviceStatus();

    char command[50];
    int temperature;

    while (1) {
        printf("Enter command (toggle, set, lock, unlock, status, exit): ");
        scanf("%s", command);

        if (strcmp(command, "toggle") == 0) {
            char deviceName[50];
            printf("Enter device name: ");
            scanf(" %[^\n]s", deviceName);
            toggleDevice(deviceName);
        } else if (strcmp(command, "set") == 0) {
            printf("Enter temperature: ");
            scanf("%d", &temperature);
            setThermostat(temperature);
        } else if (strcmp(command, "lock") == 0) {
            lockDoor();
        } else if (strcmp(command, "unlock") == 0) {
            unlockDoor();
        } else if (strcmp(command, "status") == 0) {
            printDeviceStatus();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting smart home system.\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}