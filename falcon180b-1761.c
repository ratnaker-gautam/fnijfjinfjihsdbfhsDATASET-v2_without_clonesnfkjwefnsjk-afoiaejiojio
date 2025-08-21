//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 10

typedef struct {
    char name[50];
    bool status;
} Device;

typedef struct {
    char command[50];
    bool status;
} Command;

int deviceCount = 0;
Device devices[MAX_DEVICES];
int commandCount = 0;
Command commands[MAX_COMMANDS];

void addDevice(char* name) {
    deviceCount++;
    strcpy(devices[deviceCount - 1].name, name);
    devices[deviceCount - 1].status = false;
}

void addCommand(char* command) {
    commandCount++;
    strcpy(commands[commandCount - 1].command, command);
    commands[commandCount - 1].status = false;
}

void turnOn(int deviceIndex) {
    strcpy(commands[commandCount - 1].command, "turn on ");
    strcat(commands[commandCount - 1].command, devices[deviceIndex].name);
    commands[commandCount - 1].status = true;
    commandCount++;
}

void turnOff(int deviceIndex) {
    strcpy(commands[commandCount - 1].command, "turn off ");
    strcat(commands[commandCount - 1].command, devices[deviceIndex].name);
    commands[commandCount - 1].status = true;
    commandCount++;
}

void executeCommands() {
    for (int i = 0; i < commandCount; i++) {
        if (commands[i].status == true) {
            printf("Executing command: %s\n", commands[i].command);
            if (strstr(commands[i].command, "turn on")!= NULL) {
                printf("Turning on device: %s\n", devices[deviceCount - 1].name);
                devices[deviceCount - 1].status = true;
            } else if (strstr(commands[i].command, "turn off")!= NULL) {
                printf("Turning off device: %s\n", devices[deviceCount - 1].name);
                devices[deviceCount - 1].status = false;
            }
            commands[i].status = false;
        }
    }
}

int main() {
    addDevice("Living Room Lamp");
    addDevice("Bedroom Lamp");
    addCommand("turn on Living Room Lamp");
    addCommand("turn off Bedroom Lamp");
    executeCommands();
    return 0;
}