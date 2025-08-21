//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define COMMAND_SIZE 50
#define NAME_SIZE 30

typedef enum {
    OFF,
    ON,
    TOGGLE
} State;

typedef struct {
    char name[NAME_SIZE];
    State state;
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void initializeDevices() {
    char *defaultNames[] = {"Light", "Fan", "Heater", "Air Conditioner", "Television"};
    for (int i = 0; i < 5; ++i) {
        strcpy(devices[i].name, defaultNames[i]);
        devices[i].state = OFF;
    }
    deviceCount = 5;
}

void displayDevices() {
    printf("Smart Home Devices:\n");
    for (int i = 0; i < deviceCount; ++i) {
        printf("[%d] %s - %s\n", i, devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
    printf("\n");
}

void setDeviceState(int index, State state) {
    if (index >= 0 && index < deviceCount) {
        devices[index].state = state;
        printf("%s is now %s\n", devices[index].name, state == ON ? "ON" : "OFF");
    } else {
        printf("Invalid device index!\n");
    }
}

void executeCommand(char *command) {
    char *token = strtok(command, " ");
    if (token != NULL) {
        if (strcmp(token, "list") == 0) {
            displayDevices();
        } else if (strcmp(token, "toggle") == 0) {
            token = strtok(NULL, " ");
            if (token) {
                int index = atoi(token);
                if (index >= 0 && index < deviceCount) {
                    devices[index].state = devices[index].state == ON ? OFF : ON;
                    printf("%s toggled to %s\n", devices[index].name, devices[index].state == ON ? "ON" : "OFF");
                } else {
                    printf("Invalid device index!\n");
                }
            }
        } else {
            for (int i = 0; i < deviceCount; ++i) {
                if (strcmp(token, devices[i].name) == 0) {
                    token = strtok(NULL, " ");
                    if (token && (strcmp(token, "on") == 0 || strcmp(token, "off") == 0)) {
                        setDeviceState(i, strcmp(token, "on") == 0 ? ON : OFF);
                    }
                }
            }
        }
    }
}

void runAutomation() {
    while (1) {
        char command[COMMAND_SIZE];
        printf("Enter command: ");
        if (fgets(command, COMMAND_SIZE, stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove newline character
            executeCommand(command);
        }
        sleep(1);
    }
}

int main() {
    initializeDevices();
    runAutomation();
    return 0;
}