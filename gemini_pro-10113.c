//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 10

typedef struct {
    char name[20];
    bool state;
} device;

typedef struct {
    char name[20];
    void (*function)(device*);
} command;

device devices[MAX_DEVICES];
command commands[MAX_COMMANDS];

int num_devices = 0;
int num_commands = 0;

void add_device(char *name) {
    strcpy(devices[num_devices].name, name);
    devices[num_devices].state = false;
    num_devices++;
}

void add_command(char *name, void (*function)(device*)) {
    strcpy(commands[num_commands].name, name);
    commands[num_commands].function = function;
    num_commands++;
}

void turn_on(device *device) {
    printf("%s: On\n", device->name);
    device->state = true;
}

void turn_off(device *device) {
    printf("%s: Off\n", device->name);
    device->state = false;
}

void toggle(device *device) {
    printf("%s: %s\n", device->name, device->state ? "Off" : "On");
    device->state = !device->state;
}

void list_devices() {
    for (int i = 0; i < num_devices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state ? "On" : "Off");
    }
}

void list_commands() {
    for (int i = 0; i < num_commands; i++) {
        printf("%s\n", commands[i].name);
    }
}

void execute_command(char *name) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].name, name) == 0) {
            commands[i].function(NULL);
            return;
        }
    }

    printf("Unknown command: %s\n", name);
}

int main() {
    add_device("Lamp");
    add_device("TV");
    add_device("Fridge");

    add_command("On", turn_on);
    add_command("Off", turn_off);
    add_command("Toggle", toggle);
    add_command("List devices", list_devices);
    add_command("List commands", list_commands);

    while (true) {
        char input[100];
        printf("Enter a command: ");
        gets(input);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        execute_command(input);
    }

    return 0;
}