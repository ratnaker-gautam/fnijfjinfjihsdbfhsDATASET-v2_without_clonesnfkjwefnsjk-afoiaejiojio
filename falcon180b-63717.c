//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 50
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char name[50];
    int state;
} Device;

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int deviceIndex;
} Command;

Device devices[MAX_DEVICES];
Command commands[MAX_COMMANDS];
int numDevices = 0, numCommands = 0;

void addDevice(char* name) {
    strcpy(devices[numDevices].name, name);
    devices[numDevices].state = 0;
    numDevices++;
}

void toggleDevice(int index) {
    devices[index].state =!devices[index].state;
}

void addCommand(char* command, int deviceIndex) {
    strcpy(commands[numCommands].command, command);
    commands[numCommands].deviceIndex = deviceIndex;
    numCommands++;
}

void executeCommand(int index) {
    if (commands[index].command[0] == 't') {
        toggleDevice(commands[index].deviceIndex);
    } else if (commands[index].command[0] =='s') {
        printf("Current state of %s: %s\n", devices[commands[index].deviceIndex].name, devices[commands[index].deviceIndex].state? "On" : "Off");
    }
}

int main() {
    addDevice("Living Room Lamp");
    addDevice("Bedroom Lamp");
    addCommand("turn on Living Room Lamp", 0);
    addCommand("turn off Bedroom Lamp", 1);
    addCommand("status Living Room Lamp", 0);

    while (1) {
        printf("Enter command: ");
        scanf("%s", commands[numCommands].command);
        if (strcmp(commands[numCommands].command, "exit") == 0) {
            break;
        }
        numCommands++;
    }

    for (int i = 0; i < numCommands; i++) {
        executeCommand(i);
    }

    return 0;
}