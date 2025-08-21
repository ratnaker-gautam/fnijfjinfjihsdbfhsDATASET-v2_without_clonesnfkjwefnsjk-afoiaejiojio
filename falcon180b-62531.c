//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//Define the maximum number of devices that can be controlled
#define MAX_DEVICES 10

//Define the structure of each device
typedef struct {
    char name[20];
    int status;
} Device;

//Define the global array of devices
Device devices[MAX_DEVICES];

//Function to initialize all devices to be off
void init_devices() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].status = 0;
    }
}

//Function to display the current status of all devices
void display_devices() {
    printf("Current status of all devices:\n");
    for (int i = 0; i < MAX_DEVICES; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].status? "On" : "Off");
    }
}

//Function to toggle the status of a device
void toggle_device(int index) {
    if (index >= 0 && index < MAX_DEVICES) {
        devices[index].status =!devices[index].status;
    } else {
        printf("Invalid device index.\n");
    }
}

//Function to turn a specific device on
void turn_on_device(int index) {
    if (index >= 0 && index < MAX_DEVICES) {
        devices[index].status = 1;
    } else {
        printf("Invalid device index.\n");
    }
}

//Function to turn a specific device off
void turn_off_device(int index) {
    if (index >= 0 && index < MAX_DEVICES) {
        devices[index].status = 0;
    } else {
        printf("Invalid device index.\n");
    }
}

//Function to parse user input and execute the appropriate command
void execute_command(char* input) {
    char* command = strtok(input, " ");
    char* argument = strtok(NULL, " ");

    if (strcmp(command, "init") == 0) {
        init_devices();
        printf("All devices initialized to off.\n");
    } else if (strcmp(command, "display") == 0) {
        display_devices();
    } else if (strcmp(command, "toggle") == 0) {
        toggle_device(atoi(argument));
    } else if (strcmp(command, "on") == 0) {
        turn_on_device(atoi(argument));
    } else if (strcmp(command, "off") == 0) {
        turn_off_device(atoi(argument));
    } else {
        printf("Invalid command.\n");
    }
}

//Main function
int main() {
    init_devices();
    char input[100];

    while (1) {
        printf("Enter command: ");
        scanf("%s", input);
        execute_command(input);
    }

    return 0;
}