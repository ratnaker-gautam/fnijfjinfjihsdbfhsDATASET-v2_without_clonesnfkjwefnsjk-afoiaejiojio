//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 20

typedef struct {
    char name[20];
    bool on;
} device_t;

typedef struct {
    char command[20];
    int device_index;
} command_t;

device_t devices[MAX_DEVICES];
command_t commands[MAX_COMMANDS];
int num_devices = 0;
int num_commands = 0;

void add_device(char *name) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }
    strcpy(devices[num_devices].name, name);
    devices[num_devices].on = false;
    num_devices++;
}

void toggle_device(int index) {
    if (index < 0 || index >= num_devices) {
        printf("Error: Invalid device index.\n");
        return;
    }
    devices[index].on =!devices[index].on;
}

void add_command(char *command, int device_index) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }
    strcpy(commands[num_commands].command, command);
    commands[num_commands].device_index = device_index;
    num_commands++;
}

void execute_command(int index) {
    if (index < 0 || index >= num_commands) {
        printf("Error: Invalid command index.\n");
        return;
    }
    if (commands[index].device_index < 0 || commands[index].device_index >= num_devices) {
        printf("Error: Invalid device index in command.\n");
        return;
    }
    toggle_device(commands[index].device_index);
}

int main() {
    add_device("Living Room Light");
    add_device("Bedroom Light");
    add_command("Turn on living room light", 0);
    add_command("Turn off bedroom light", 1);
    int choice;
    while (true) {
        printf("1. Add device\n2. Add command\n3. Execute command\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1: {
                char name[20];
                printf("Enter device name: ");
                scanf("%s", name);
                add_device(name);
                break;
            }
            case 2: {
                char command[20];
                int device_index;
                printf("Enter command: ");
                scanf("%s", command);
                printf("Enter device index: ");
                scanf("%d", &device_index);
                add_command(command, device_index);
                break;
            }
            case 3: {
                int index;
                printf("Enter command index: ");
                scanf("%d", &index);
                execute_command(index);
                break;
            }
            case 4: {
                exit(0);
            }
            default: {
                printf("Invalid choice.\n");
            }
        }
    }
    return 0;
}