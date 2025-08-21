//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[30];
    State state;
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void initializeDevices() {
    strcpy(devices[deviceCount].name, "Living Room Light");
    devices[deviceCount++].state = OFF;
    strcpy(devices[deviceCount].name, "Bedroom Light");
    devices[deviceCount++].state = OFF;
    strcpy(devices[deviceCount].name, "Heating System");
    devices[deviceCount++].state = OFF;
    strcpy(devices[deviceCount].name, "Security Camera");
    devices[deviceCount++].state = OFF;
    // Add more devices as needed
}

void displayDevices() {
    printf("\n--- Smart Home Devices ---\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%d. %s - %s\n", i + 1, devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
}

void toggleDevice(int index) {
    if (index < 0 || index >= deviceCount) {
        printf("Invalid device index.\n");
        return;
    }
    devices[index].state = (devices[index].state == OFF) ? ON : OFF;
    printf("%s has been turned %s.\n", devices[index].name, devices[index].state == ON ? "ON" : "OFF");
}

void handleCommand(char *command) {
    int deviceIndex;
    if (strcmp(command, "exit") == 0) {
        printf("Exiting the Smart Home Automation System.\n");
        exit(0);
    } else if (sscanf(command, "toggle %d", &deviceIndex) == 1) {
        toggleDevice(deviceIndex - 1);
    } else {
        printf("Unknown command. Please use 'toggle <device_number>' or 'exit'.\n");
    }
}

int main() {
    char command[100];

    initializeDevices();

    printf("Welcome to the Smart Home Automation System!\n");
    while (1) {
        displayDevices();
        printf("\nEnter a command (e.g., 'toggle 1' to toggle Living Room Light, 'exit' to quit): ");
        fgets(command, sizeof(command), stdin);

        // Remove trailing newline character from fgets
        command[strcspn(command, "\n")] = 0;

        handleCommand(command);
    }

    return 0;
}