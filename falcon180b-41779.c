//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 20

typedef struct {
    char name[50];
    int state;
    char command[50];
} Device;

void addDevice(Device *devices, int numDevices, char *name) {
    int i;
    for (i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            printf("Device already exists.\n");
            return;
        }
    }
    strcpy(devices[numDevices].name, name);
    devices[numDevices].state = 0;
    strcpy(devices[numDevices].command, "");
    numDevices++;
}

void removeDevice(Device *devices, int numDevices, char *name) {
    int i;
    for (i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            memmove(&devices[i], &devices[i + 1], (numDevices - i - 1) * sizeof(Device));
            numDevices--;
            return;
        }
    }
    printf("Device not found.\n");
}

void toggleDevice(Device *devices, int numDevices, char *name) {
    int i;
    for (i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state =!devices[i].state;
            printf("Device %s toggled.\n", devices[i].name);
            return;
        }
    }
    printf("Device not found.\n");
}

void setCommand(Device *devices, int numDevices, char *name, char *command) {
    int i;
    for (i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            strcpy(devices[i].command, command);
            printf("Command set for device %s.\n", devices[i].name);
            return;
        }
    }
    printf("Device not found.\n");
}

void executeCommand(Device *devices, int numDevices, char *name) {
    int i;
    for (i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            system(devices[i].command);
            printf("Command executed for device %s.\n", devices[i].name);
            return;
        }
    }
    printf("Device not found.\n");
}

int main() {
    Device devices[MAX_DEVICES];
    int numDevices = 0;

    addDevice(devices, numDevices, "Living Room Light");
    addDevice(devices, numDevices, "Bedroom Light");
    addDevice(devices, numDevices, "Kitchen Light");

    toggleDevice(devices, numDevices, "Living Room Light");

    setCommand(devices, numDevices, "Living Room Light", "echo 'Light on'");

    executeCommand(devices, numDevices, "Living Room Light");

    removeDevice(devices, numDevices, "Bedroom Light");

    return 0;
}