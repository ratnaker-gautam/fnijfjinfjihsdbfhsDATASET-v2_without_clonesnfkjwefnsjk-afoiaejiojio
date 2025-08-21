//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char name[20];
    int status;
} Device;

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int deviceIndex;
} Command;

int numDevices = 0;
Device devices[MAX_DEVICES];
int numCommands = 0;
Command commands[MAX_COMMANDS];

void addDevice(char* name) {
    strcpy(devices[numDevices].name, name);
    devices[numDevices].status = 0;
    numDevices++;
}

void addCommand(char* command, int deviceIndex) {
    strcpy(commands[numCommands].command, command);
    commands[numCommands].deviceIndex = deviceIndex;
    numCommands++;
}

void executeCommand(int index) {
    Device* device = &devices[commands[index].deviceIndex];
    if (strcmp(commands[index].command, "on") == 0) {
        device->status = 1;
        printf("Turning on %s\n", device->name);
    } else if (strcmp(commands[index].command, "off") == 0) {
        device->status = 0;
        printf("Turning off %s\n", device->name);
    } else {
        printf("Invalid command\n");
    }
}

void processCommands() {
    char input[MAX_COMMAND_LENGTH];
    printf("Enter commands (device name followed by on/off):\n");
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        char* command = strtok(input, " ");
        char* deviceName = strtok(NULL, " ");
        int deviceIndex = -1;
        for (int i = 0; i < numDevices; i++) {
            if (strcmp(devices[i].name, deviceName) == 0) {
                deviceIndex = i;
                break;
            }
        }
        if (deviceIndex == -1) {
            printf("Device not found\n");
        } else {
            addCommand(command, deviceIndex);
        }
    }
}

int main() {
    printf("Smart Home Light Control\n");
    addDevice("Living Room");
    addDevice("Bedroom");
    processCommands();
    for (int i = 0; i < numCommands; i++) {
        executeCommand(i);
    }
    return 0;
}