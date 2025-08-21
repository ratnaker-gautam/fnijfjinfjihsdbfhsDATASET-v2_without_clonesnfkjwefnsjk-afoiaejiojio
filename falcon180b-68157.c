//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define maximum length of command
#define MAX_COMMAND_LENGTH 100

// Define maximum number of devices
#define MAX_DEVICES 10

// Define structure for each device
typedef struct {
    char name[20];
    int status;
} Device;

// Define global variables for devices
Device devices[MAX_DEVICES];

// Function to initialize devices
void init_devices() {
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        devices[i].status = 0;
        strcpy(devices[i].name, "Device ");
        int j;
        for (j = 0; j < i; j++) {
            strcat(devices[i].name, " ");
        }
        strcat(devices[i].name, "1");
    }
}

// Function to print devices
void print_devices() {
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        printf("%s: %d\n", devices[i].name, devices[i].status);
    }
}

// Function to toggle device status
void toggle_device(int index) {
    devices[index].status =!devices[index].status;
    printf("Device %s status toggled.\n", devices[index].name);
}

// Function to turn on/off all devices
void turn_all_devices(int status) {
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        devices[i].status = status;
        printf("Device %s turned %s.\n", devices[i].name, status? "on" : "off");
    }
}

// Function to process command
void process_command(char *command) {
    int index;
    char action[20];
    strcpy(action, "");
    char *token = strtok(command, " ");
    while (token!= NULL) {
        strcat(action, token);
        strcat(action, " ");
        token = strtok(NULL, " ");
    }
    strcat(action, "\0");
    if (strcmp(action, "toggle") == 0) {
        index = atoi(strtok(command, " "));
        toggle_device(index);
    } else if (strcmp(action, "turn") == 0) {
        index = atoi(strtok(command, " "));
        int status = atoi(strtok(NULL, " "));
        turn_all_devices(status);
    } else {
        printf("Invalid command.\n");
    }
}

// Main function
int main() {
    init_devices();
    int i;
    for (i = 0; i < MAX_DEVICES; i++) {
        printf("%s: %d\n", devices[i].name, devices[i].status);
    }
    char command[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        process_command(command);
    }
    return 0;
}