//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 50

typedef struct {
    char name[50];
    bool isOn;
} Device;

typedef struct {
    char name[50];
    char command[100];
} Command;

Device devices[MAX_DEVICES];
Command commands[MAX_COMMANDS];
int numDevices, numCommands;

void addDevice(char* name) {
    strcpy(devices[numDevices].name, name);
    devices[numDevices].isOn = false;
    numDevices++;
}

void addCommand(char* name, char* command) {
    strcpy(commands[numCommands].name, name);
    strcpy(commands[numCommands].command, command);
    numCommands++;
}

void executeCommand(char* commandName) {
    for (int i = 0; i < numCommands; i++) {
        if (strcmp(commands[i].name, commandName) == 0) {
            system(commands[i].command);
            break;
        }
    }
}

void turnOnDevice(char* deviceName) {
    for (int i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, deviceName) == 0) {
            devices[i].isOn = true;
            break;
        }
    }
}

void turnOffDevice(char* deviceName) {
    for (int i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, deviceName) == 0) {
            devices[i].isOn = false;
            break;
        }
    }
}

void checkDeviceStatus(char* deviceName) {
    for (int i = 0; i < numDevices; i++) {
        if (strcmp(devices[i].name, deviceName) == 0) {
            if (devices[i].isOn) {
                printf("%s is on.\n", devices[i].name);
            } else {
                printf("%s is off.\n", devices[i].name);
            }
            break;
        }
    }
}

int main() {
    // Initialize devices
    addDevice("Living Room Lamp");
    addDevice("Bedroom Lamp");
    addDevice("Kitchen Light");

    // Initialize commands
    addCommand("Turn on living room lamp", "echo 1 > /sys/class/leds/led1/brightness");
    addCommand("Turn off living room lamp", "echo 0 > /sys/class/leds/led1/brightness");
    addCommand("Turn on bedroom lamp", "echo 1 > /sys/class/leds/led2/brightness");
    addCommand("Turn off bedroom lamp", "echo 0 > /sys/class/leds/led2/brightness");
    addCommand("Turn on kitchen light", "echo 1 > /sys/class/leds/led3/brightness");
    addCommand("Turn off kitchen light", "echo 0 > /sys/class/leds/led3/brightness");

    // Test commands
    executeCommand("Turn on living room lamp");
    executeCommand("Turn off bedroom lamp");

    // Check device status
    checkDeviceStatus("Living Room Lamp");
    checkDeviceStatus("Bedroom Lamp");
    checkDeviceStatus("Kitchen Light");

    return 0;
}