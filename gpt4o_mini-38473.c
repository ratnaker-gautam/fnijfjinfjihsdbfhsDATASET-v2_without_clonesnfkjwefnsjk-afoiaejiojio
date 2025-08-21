//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int is_on;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char* device_name) {
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, device_name, NAME_LENGTH - 1);
        devices[device_count].is_on = 0;
        device_count++;
        printf("Device '%s' added successfully!\n", device_name);
    } else {
        printf("Device limit reached. Cannot add more devices.\n");
    }
}

void toggle_device(const char* device_name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, device_name) == 0) {
            devices[i].is_on = !devices[i].is_on;
            printf("Device '%s' is now %s.\n", devices[i].name, devices[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found!\n", device_name);
}

void list_devices() {
    printf("Listing all devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf(" - %s: %s\n", devices[i].name, devices[i].is_on ? "ON" : "OFF");
    }
}

void user_interface() {
    char command[50];
    char device_name[NAME_LENGTH];

    while (1) {
        printf("\nSmart Home Automation\n");
        printf("Commands: add [device], toggle [device], list, exit\n");
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "add ", 4) == 0) {
            strncpy(device_name, command + 4, NAME_LENGTH - 1);
            add_device(device_name);
        } else if (strncmp(command, "toggle ", 7) == 0) {
            strncpy(device_name, command + 7, NAME_LENGTH - 1);
            toggle_device(device_name);
        } else if (strcmp(command, "list") == 0) {
            list_devices();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Automation. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Smart Home Automation System!\n");

    // Pre-load some devices
    add_device("Living Room Light");
    add_device("Kitchen Light");
    add_device("Bedroom Thermostat");
    add_device("Garage Door");

    // Start the user interface
    user_interface();

    return 0;
}