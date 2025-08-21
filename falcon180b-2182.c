//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 80
#define MAX_NUM_DEVICES 50
#define MAX_DEVICE_NAME_LENGTH 20
#define MAX_DEVICE_STATE_LENGTH 10

typedef struct {
    char name[MAX_DEVICE_NAME_LENGTH];
    char state[MAX_DEVICE_STATE_LENGTH];
    int isOn;
} Device;

int numDevices = 0;
Device devices[MAX_NUM_DEVICES];

void addDevice(char* name, char* state) {
    if (numDevices >= MAX_NUM_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }

    strcpy(devices[numDevices].name, name);
    strcpy(devices[numDevices].state, state);
    devices[numDevices].isOn = 0;

    numDevices++;
}

void toggleDevice(char* deviceName) {
    int deviceIndex = -1;

    for (int i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, deviceName) == 0) {
            deviceIndex = i;
            break;
        }
    }

    if (deviceIndex == -1) {
        printf("Error: Device not found.\n");
        return;
    }

    devices[deviceIndex].isOn =!devices[deviceIndex].isOn;

    if (devices[deviceIndex].isOn) {
        printf("Device %s turned on.\n", devices[deviceIndex].name);
    } else {
        printf("Device %s turned off.\n", devices[deviceIndex].name);
    }
}

void printDeviceStatus(char* deviceName) {
    int deviceIndex = -1;

    for (int i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, deviceName) == 0) {
            deviceIndex = i;
            break;
        }
    }

    if (deviceIndex == -1) {
        printf("Error: Device not found.\n");
        return;
    }

    printf("Device %s is %s.\n", devices[deviceIndex].name, devices[deviceIndex].state);
}

int main() {
    addDevice("Living Room Light", "Off");
    addDevice("Bedroom Light", "Off");
    addDevice("Kitchen Light", "Off");

    while (1) {
        printf("Enter command: ");
        char command[MAX_COMMAND_LENGTH];
        scanf("%s", command);

        if (strcmp(command, "list") == 0) {
            printf("Devices:\n");
            for (int i = 0; i < numDevices; i++) {
                printf("%s - %s\n", devices[i].name, devices[i].state);
            }
        } else if (strcmp(command, "on") == 0) {
            char deviceName[MAX_DEVICE_NAME_LENGTH];
            printf("Enter device name: ");
            scanf("%s", deviceName);
            toggleDevice(deviceName);
        } else if (strcmp(command, "off") == 0) {
            char deviceName[MAX_DEVICE_NAME_LENGTH];
            printf("Enter device name: ");
            scanf("%s", deviceName);
            toggleDevice(deviceName);
        } else if (strcmp(command, "status") == 0) {
            char deviceName[MAX_DEVICE_NAME_LENGTH];
            printf("Enter device name: ");
            scanf("%s", deviceName);
            printDeviceStatus(deviceName);
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}