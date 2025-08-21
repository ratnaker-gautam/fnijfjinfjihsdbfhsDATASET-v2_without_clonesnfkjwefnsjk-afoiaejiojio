//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 50
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char name[MAX_COMMAND_LENGTH];
    bool (*func)(int device_id, int arg);
} command_t;

int device_ids[MAX_DEVICES];
int num_devices;
command_t commands[MAX_COMMANDS];
int num_commands;

void add_device(int id) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }
    device_ids[num_devices++] = id;
}

void add_command(char *name, bool (*func)(int device_id, int arg)) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }
    strncpy(commands[num_commands].name, name, MAX_COMMAND_LENGTH);
    commands[num_commands].func = func;
    num_commands++;
}

bool turn_on(int device_id, int arg) {
    printf("Turning on device %d...\n", device_id);
    return true;
}

bool turn_off(int device_id, int arg) {
    printf("Turning off device %d...\n", device_id);
    return true;
}

bool set_brightness(int device_id, int arg) {
    printf("Setting brightness of device %d to %d...\n", device_id, arg);
    return true;
}

int main() {
    add_device(1);
    add_device(2);
    add_command("turn_on", turn_on);
    add_command("turn_off", turn_off);
    add_command("set_brightness", set_brightness);

    int device_id;
    char command[MAX_COMMAND_LENGTH];

    while (true) {
        printf("Enter device ID: ");
        scanf("%d", &device_id);

        if (device_id < 1 || device_id > num_devices) {
            printf("Invalid device ID.\n");
            continue;
        }

        printf("Enter command: ");
        scanf("%s", command);

        bool found = false;
        for (int i = 0; i < num_commands; i++) {
            if (strcmp(command, commands[i].name) == 0) {
                commands[i].func(device_id, 0);
                found = true;
                break;
            }
        }

        if (!found) {
            printf("Invalid command.\n");
        }
    }

    return 0;
}