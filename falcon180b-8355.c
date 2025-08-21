//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_DEVICES 10
#define MAX_COMMANDS 10

// Device structure
typedef struct {
    char name[20];
    char address[50];
} device_t;

// Command structure
typedef struct {
    char name[20];
    char address[50];
    char command[50];
} command_t;

int num_devices = 0;
int num_commands = 0;

device_t devices[MAX_DEVICES];
command_t commands[MAX_COMMANDS];

void add_device(char *name, char *address) {
    if (num_devices >= MAX_DEVICES) {
        printf("Error: Maximum number of devices reached.\n");
        return;
    }

    strcpy(devices[num_devices].name, name);
    strcpy(devices[num_devices].address, address);

    num_devices++;
}

void add_command(char *name, char *address, char *command) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        return;
    }

    strcpy(commands[num_commands].name, name);
    strcpy(commands[num_commands].address, address);
    strcpy(commands[num_commands].command, command);

    num_commands++;
}

void execute_command(char *command) {
    int i;

    for (i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].name, command) == 0) {
            // Open serial port and send command
            int fd = open(commands[i].address, O_RDWR);

            if (fd == -1) {
                printf("Error: Could not open serial port.\n");
                return;
            }

            write(fd, commands[i].command, strlen(commands[i].command));
            close(fd);

            printf("Command sent to %s.\n", commands[i].name);
            return;
        }
    }

    printf("Command not found.\n");
}

int main() {
    // Add devices and commands here
    add_device("Living Room Light", "/dev/ttyUSB0");
    add_command("Turn On Light", "/dev/ttyUSB0", "ON");
    add_command("Turn Off Light", "/dev/ttyUSB0", "OFF");

    while (1) {
        char input[100];
        printf("Enter command: ");
        scanf("%s", input);

        execute_command(input);
    }

    return 0;
}