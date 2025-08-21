//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10

typedef struct {
    char name[30];
    int status; // 0 for OFF, 1 for ON
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char* name) {
    if (device_count < MAX_DEVICES) {
        strcpy(devices[device_count].name, name);
        devices[device_count].status = 0; // default to OFF
        device_count++;
        printf("Device '%s' added.\n", name);
    } else {
        printf("Device limit reached. Cannot add '%s'.\n", name);
    }
}

void toggle_device(const char* name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status; // toggle status
            const char* state = devices[i].status ? "ON" : "OFF";
            printf("Device '%s' is now %s.\n", name, state);
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void list_devices() {
    printf("\n--- List of Smart Devices ---\n");
    for (int i = 0; i < device_count; i++) {
        const char* state = devices[i].status ? "ON" : "OFF";
        printf("%s: %s\n", devices[i].name, state);
    }
    printf("------------------------------\n");
}

void run_command(const char* command) {
    if (strcmp(command, "list") == 0) {
        list_devices();
    } else if (strncmp(command, "toggle ", 7) == 0) {
        toggle_device(command + 7);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void read_input() {
    char command[50];
    while (1) {
        printf("\nEnter command (type 'list' to see devices or 'exit' to quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // remove newline character
        
        if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Automation. Goodbye!\n");
            break;
        } else {
            run_command(command);
        }
    }
}

void initialize_devices() {
    add_device("Living Room Light");
    add_device("Kitchen Light");
    add_device("Bedroom Light");
    add_device("Garage Door");
    add_device("Thermostat");
}

int main() {
    printf("Welcome to the Smart Home Automation System!\n");
    initialize_devices();
    read_input();
    
    return 0;
}