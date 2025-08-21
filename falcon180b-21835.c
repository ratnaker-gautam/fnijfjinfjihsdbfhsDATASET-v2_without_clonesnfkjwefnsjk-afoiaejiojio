//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 50

// Device structure
typedef struct {
    char name[20];
    int status;
} Device;

// Command structure
typedef struct {
    char action[20];
    int deviceIndex;
    int parameter;
} Command;

// Initialize devices with default status (off)
void initDevices(Device* devices) {
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        strcpy(devices[i].name, "Device");
        devices[i].status = 0;
    }
}

// Initialize commands with default values
void initCommands(Command* commands) {
    int i;
    for (i = 0; i < MAX_COMMANDS; i++) {
        strcpy(commands[i].action, "");
        commands[i].deviceIndex = -1;
        commands[i].parameter = 0;
    }
}

// Add a new command
void addCommand(Command* commands, char* action, int deviceIndex, int parameter) {
    int i;
    for (i = 0; i < MAX_COMMANDS; i++) {
        if (strcmp(commands[i].action, "") == 0) {
            strcpy(commands[i].action, action);
            commands[i].deviceIndex = deviceIndex;
            commands[i].parameter = parameter;
            return;
        }
    }
}

// Execute a command
void executeCommand(Device* devices, Command* commands, int commandIndex) {
    if (strcmp(commands[commandIndex].action, "turn on") == 0) {
        devices[commands[commandIndex].deviceIndex].status = 1;
        printf("Turning on device %s\n", devices[commands[commandIndex].deviceIndex].name);
    } else if (strcmp(commands[commandIndex].action, "turn off") == 0) {
        devices[commands[commandIndex].deviceIndex].status = 0;
        printf("Turning off device %s\n", devices[commands[commandIndex].deviceIndex].name);
    } else if (strcmp(commands[commandIndex].action, "set temperature") == 0) {
        printf("Setting temperature of device %s to %d\n", devices[commands[commandIndex].deviceIndex].name, commands[commandIndex].parameter);
    } else {
        printf("Unknown command: %s\n", commands[commandIndex].action);
    }
}

// Main function
int main() {
    Device devices[MAX_DEVICES];
    Command commands[MAX_COMMANDS];

    initDevices(devices);
    initCommands(commands);

    addCommand(commands, "turn on", 0, 0);
    addCommand(commands, "turn off", 0, 0);
    addCommand(commands, "set temperature", 0, 25);

    executeCommand(devices, commands, 0);
    executeCommand(devices, commands, 1);
    executeCommand(devices, commands, 2);

    return 0;
}