//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 50
#define COMMAND_LENGTH 100

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    bool state; // true for ON, false for OFF
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void initialize_devices() {
    strcpy(devices[device_count].name, "Living Room Lights");
    devices[device_count++].state = false; // Initially OFF

    strcpy(devices[device_count].name, "Thermostat");
    devices[device_count++].state = false; // Initially OFF

    strcpy(devices[device_count].name, "Security System");
    devices[device_count++].state = true; // Initially ON

    strcpy(devices[device_count].name, "Home Cinema");
    devices[device_count++].state = false; // Initially OFF
}

void toggle_device(int index) {
    devices[index].state = !devices[index].state;
    printf("%s is now %s\n", devices[index].name, devices[index].state ? "ON" : "OFF");
}

void display_devices() {
    printf("\nAvailable Smart Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%d: %s [%s]\n", i + 1, devices[i].name, devices[i].state ? "ON" : "OFF");
    }
}

void handle_command(char *command) {
    int index;
    if (sscanf(command, "toggle %d", &index) == 1 && index > 0 && index <= device_count) {
        toggle_device(index - 1);
    } else if (strcmp(command, "status") == 0) {
        display_devices();
    } else if (strcmp(command, "exit") == 0) {
        printf("Exiting Smart Home Automation System.\n");
        exit(0);
    } else {
        printf("Invalid command. Please try again.\n");
    }
}

void activate_automation() {
    printf("Activating home automation systems...\n");
    sleep(2);
    printf("Home automation systems fully operational.\n");
    display_devices();
}

int main() {
    char command[COMMAND_LENGTH];

    printf("Welcome to the Futuristic Smart Home Automation System!\n");
    initialize_devices();
    activate_automation();

    while (true) {
        printf("Enter a command (toggle <device_number>, status, exit): ");
        fgets(command, COMMAND_LENGTH, stdin);
        
        // Remove trailing newline character
        command[strcspn(command, "\n")] = 0;
        
        handle_command(command);
    }

    return 0;
}