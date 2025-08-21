//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: energetic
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
    strcpy(devices[deviceCount].name, "Living Room Lights");
    devices[deviceCount++].state = OFF;
    
    strcpy(devices[deviceCount].name, "Kitchen Lights");
    devices[deviceCount++].state = OFF;

    strcpy(devices[deviceCount].name, "Bedroom Lights");
    devices[deviceCount++].state = OFF;

    strcpy(devices[deviceCount].name, "HVAC System");
    devices[deviceCount++].state = OFF;

    strcpy(devices[deviceCount].name, "Security Camera");
    devices[deviceCount++].state = OFF;
}

void displayDevices() {
    printf("\n=== Smart Home Device Status ===\n");
    for(int i = 0; i < deviceCount; i++) {
        printf("%d: %s - %s\n", i + 1, devices[i].name, devices[i].state == OFF ? "OFF" : "ON");
    }
    printf("=================================\n");
}

void toggleDevice(int index) {
    if(index < 0 || index >= deviceCount) {
        printf("Invalid device choice!\n");
        return;
    }
    
    devices[index].state = (devices[index].state == OFF) ? ON : OFF;
    printf("%s is now %s!\n", devices[index].name, devices[index].state == ON ? "ON" : "OFF");
}

void executeCommand(char *command) {
    if(strcmp(command, "list") == 0) {
        displayDevices();
    } else if (strstr(command, "toggle") != NULL) {
        int deviceNumber = atoi(&command[7]) - 1;
        toggleDevice(deviceNumber);
    } else if (strcmp(command, "exit") == 0) {
        printf("Exiting Smart Home Automation System... Bye!\n");
        exit(0);
    } else {
        printf("Unknown command! Try 'list', 'toggle <device_number>', or 'exit'.\n");
    }
}

int main() {
    char command[50];
    
    printf("Welcome to the Smart Home Automation System!\n");
    initializeDevices();
    
    while(1) {
        printf("\nEnter a command (list, toggle <device_number>, exit): ");
        fgets(command, sizeof(command), stdin);
        
        // Remove trailing newline character from the command
        command[strcspn(command, "\n")] = 0;
        
        executeCommand(command);
    }
    
    return 0;
}