//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char name[50];
    int status;
} Device;

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int deviceIndex;
} Command;

Device devices[MAX_DEVICES];
Command commands[MAX_COMMANDS];
int numDevices = 0;
int numCommands = 0;

void addDevice(char* name) {
    strcpy(devices[numDevices].name, name);
    devices[numDevices].status = 0;
    numDevices++;
}

void turnOnDevice(int deviceIndex) {
    if (deviceIndex >= 0 && deviceIndex < numDevices) {
        devices[deviceIndex].status = 1;
        printf("Device %s turned on.\n", devices[deviceIndex].name);
    } else {
        printf("Invalid device index.\n");
    }
}

void turnOffDevice(int deviceIndex) {
    if (deviceIndex >= 0 && deviceIndex < numDevices) {
        devices[deviceIndex].status = 0;
        printf("Device %s turned off.\n", devices[deviceIndex].name);
    } else {
        printf("Invalid device index.\n");
    }
}

void addCommand(char* command, int deviceIndex) {
    strcpy(commands[numCommands].command, command);
    commands[numCommands].deviceIndex = deviceIndex;
    numCommands++;
}

void executeCommand(int commandIndex) {
    if (commandIndex >= 0 && commandIndex < numCommands) {
        Device* device = &devices[commands[commandIndex].deviceIndex];
        if (strcmp(commands[commandIndex].command, "turn on") == 0) {
            turnOnDevice(commands[commandIndex].deviceIndex);
        } else if (strcmp(commands[commandIndex].command, "turn off") == 0) {
            turnOffDevice(commands[commandIndex].deviceIndex);
        } else {
            printf("Invalid command.\n");
        }
    } else {
        printf("Invalid command index.\n");
    }
}

int main() {
    addDevice("Living room lights");
    addDevice("Bedroom lights");
    addDevice("Kitchen lights");
    addCommand("turn on living room lights", 0);
    addCommand("turn off bedroom lights", 1);
    addCommand("turn on kitchen lights", 2);

    executeCommand(0);
    executeCommand(1);
    executeCommand(2);

    return 0;
}