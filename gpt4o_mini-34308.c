//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    bool status; // true for ON, false for OFF
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

// Function prototypes
void add_device(const char *name);
void toggle_device(const char *name);
void show_devices();
void secure_input(char *buffer, size_t size);

int main() {
    char command[NAME_LENGTH];

    printf("Smart Home Automation System\n");
    printf("-----------------------------\n");

    while (true) {
        printf("Enter command (add, toggle, show, exit): ");
        secure_input(command, sizeof(command));

        if (strcmp(command, "add") == 0) {
            char name[NAME_LENGTH];
            printf("Enter device name to add: ");
            secure_input(name, sizeof(name));
            add_device(name);
        } else if (strcmp(command, "toggle") == 0) {
            char name[NAME_LENGTH];
            printf("Enter device name to toggle: ");
            secure_input(name, sizeof(name));
            toggle_device(name);
        } else if (strcmp(command, "show") == 0) {
            show_devices();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the system.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}

void add_device(const char *name) {
    if (device_count >= MAX_DEVICES) {
        printf("Device limit reached. Cannot add more devices.\n");
        return;
    }

    // Check if the device already exists
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            printf("Device '%s' already exists.\n", name);
            return;
        }
    }

    // Add new device
    strcpy(devices[device_count].name, name);
    devices[device_count].status = false; // Turned OFF by default
    device_count++;
    printf("Device '%s' added successfully.\n", name);
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status;
            printf("Device '%s' is now %s.\n", name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void show_devices() {
    if (device_count == 0) {
        printf("No devices added yet.\n");
        return;
    }

    printf("Current devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("  %s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
}

void secure_input(char *buffer, size_t size) {
    fgets(buffer, size, stdin);
    // Remove newline character
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}