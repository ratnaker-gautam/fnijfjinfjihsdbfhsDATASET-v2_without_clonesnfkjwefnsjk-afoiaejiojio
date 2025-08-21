//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 50

typedef struct {
    char name[50];
    char ip_address[20];
    char mac_address[20];
    bool is_on;
} device_t;

typedef struct {
    char command[50];
    bool is_valid;
} command_t;

device_t devices[MAX_DEVICES];
command_t commands[MAX_COMMANDS];
int num_devices = 0;
int num_commands = 0;

void add_device(char* name, char* ip_address, char* mac_address) {
    strcpy(devices[num_devices].name, name);
    strcpy(devices[num_devices].ip_address, ip_address);
    strcpy(devices[num_devices].mac_address, mac_address);
    devices[num_devices].is_on = false;
    num_devices++;
}

void add_command(char* command) {
    strcpy(commands[num_commands].command, command);
    commands[num_commands].is_valid = false;
    num_commands++;
}

void print_devices() {
    printf("Devices:\n");
    for (int i = 0; i < num_devices; i++) {
        printf("%s\n", devices[i].name);
    }
}

void print_commands() {
    printf("Commands:\n");
    for (int i = 0; i < num_commands; i++) {
        printf("%s\n", commands[i].command);
    }
}

int main() {
    add_device("Living Room Lamp", "192.168.0.1", "00:11:22:33:44:55");
    add_device("Bedroom Lamp", "192.168.0.2", "00:11:22:33:44:56");
    add_command("turn on lamp");
    add_command("turn off lamp");

    print_devices();
    print_commands();

    return 0;
}