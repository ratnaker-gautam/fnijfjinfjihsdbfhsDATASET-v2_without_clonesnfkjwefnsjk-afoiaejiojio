//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int status; // 0: OFF, 1: ON
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void initialize_device(const char *name) {
    if (device_count < MAX_DEVICES) {
        strcpy(devices[device_count].name, name);
        devices[device_count].status = 0; // Initial status is OFF
        device_count++;
        printf("Device '%s' initialized.\n", name);
    } else {
        printf("Device limit reached. Cannot add '%s'.\n", name);
    }
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status; // Toggle status
            printf("Device '%s' is now %s.\n", name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found.\n", name);
}

void print_device_status() {
    printf("\nCurrent Device Status:\n");
    for (int i = 0; i < device_count; i++) {
        printf(" - %s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }
    printf("\n");
}

void command_prompt() {
    char command[NAME_LENGTH];
    printf("Enter a command (add, toggle, status, exit):\n");

    while (1) {
        printf("> ");
        fgets(command, NAME_LENGTH, stdin);
        
        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        } else if (strcmp(command, "status") == 0) {
            print_device_status();
        } else if (strncmp(command, "add ", 4) == 0) {
            initialize_device(command + 4);
        } else if (strncmp(command, "toggle ", 7) == 0) {
            toggle_device(command + 7);
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Smart Home Automation System\n");
    command_prompt();
    return 0;
}