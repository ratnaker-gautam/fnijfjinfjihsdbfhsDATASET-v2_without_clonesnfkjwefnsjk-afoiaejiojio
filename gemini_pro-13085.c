//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 10

typedef struct device {
    char name[20];
    bool state;
    char commands[MAX_COMMANDS][20];
    int num_commands;
} device;

device devices[MAX_DEVICES];
int num_devices = 0;

void add_device(char *name, bool state, char **commands, int num_commands) {
    strcpy(devices[num_devices].name, name);
    devices[num_devices].state = state;
    for (int i = 0; i < num_commands; i++) {
        strcpy(devices[num_devices].commands[i], commands[i]);
    }
    devices[num_devices].num_commands = num_commands;
    num_devices++;
}

void print_devices() {
    for (int i = 0; i < num_devices; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].state ? "on" : "off");
    }
}

void execute_command(char *command) {
    for (int i = 0; i < num_devices; i++) {
        for (int j = 0; j < devices[i].num_commands; j++) {
            if (strcmp(command, devices[i].commands[j]) == 0) {
                devices[i].state = !devices[i].state;
                printf("%s: %s\n", devices[i].name, devices[i].state ? "on" : "off");
            }
        }
    }
}

int main() {
    add_device("Light 1", false, (char *[]) {"on", "off"}, 2);
    add_device("Light 2", false, (char *[]) {"on", "off"}, 2);
    add_device("Fan", false, (char *[]) {"on", "off"}, 2);

    print_devices();

    execute_command("on Light 1");
    execute_command("on Fan");

    print_devices();

    return 0;
}