//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_DEVICE_COUNT 10

// Device structure
typedef struct {
    char name[20];
    bool isOn;
} Device;

// Command structure
typedef struct {
    char action[20];
    char deviceName[20];
    bool isOn;
} Command;

// Function to split a string into words
void split(char* str, char* words[], int maxWords) {
    char* token = strtok(str, " ");
    int wordCount = 0;

    while (token!= NULL && wordCount < maxWords) {
        strcpy(words[wordCount], token);
        wordCount++;
        token = strtok(NULL, " ");
    }
}

// Function to process a command
void processCommand(Device* devices, int deviceCount, Command* command) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(command->deviceName, devices[i].name) == 0) {
            if (command->isOn == true) {
                devices[i].isOn = true;
            } else {
                devices[i].isOn = false;
            }
            break;
        }
    }
}

// Function to print device status
void printDeviceStatus(Device* devices, int deviceCount) {
    for (int i = 0; i < deviceCount; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].isOn? "On" : "Off");
    }
}

int main() {
    Device devices[MAX_DEVICE_COUNT];
    int deviceCount = 0;
    char input[MAX_COMMAND_LENGTH];

    // Initialize devices
    strcpy(devices[deviceCount].name, "Living Room Light");
    devices[deviceCount++].isOn = false;

    strcpy(devices[deviceCount].name, "Bedroom Light");
    devices[deviceCount++].isOn = false;

    strcpy(devices[deviceCount].name, "Kitchen Light");
    devices[deviceCount++].isOn = false;

    while (true) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        // Split input into words
        char words[MAX_COMMAND_LENGTH][20];
        int wordCount = 0;
        split(input, words, MAX_COMMAND_LENGTH);

        // Process command
        if (wordCount >= 3 && strcmp(words[0], "turn") == 0) {
            if (strcmp(words[1], "on") == 0) {
                strcpy(words[2], "true");
            } else if (strcmp(words[1], "off") == 0) {
                strcpy(words[2], "false");
            }
            Command command;
            strcpy(command.action, words[0]);
            strcpy(command.deviceName, words[2]);
            command.isOn = atoi(words[2]) == 1? true : false;
            processCommand(devices, deviceCount, &command);
        } else if (wordCount >= 2 && strcmp(words[0], "status") == 0) {
            printDeviceStatus(devices, deviceCount);
        }
    }

    return 0;
}