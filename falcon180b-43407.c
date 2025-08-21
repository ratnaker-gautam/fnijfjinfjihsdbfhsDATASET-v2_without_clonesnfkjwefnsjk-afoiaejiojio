//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_NUM_COMMANDS 100
#define MAX_COMMAND_NAME_LENGTH 20
#define MAX_COMMAND_VALUE_LENGTH 80

typedef struct {
    char name[MAX_COMMAND_NAME_LENGTH];
    char value[MAX_COMMAND_VALUE_LENGTH];
} command_t;

void process_command(command_t *command) {
    if (strcmp(command->name, "turn_on") == 0) {
        // Turn on the device
        printf("Turning on device\n");
    } else if (strcmp(command->name, "turn_off") == 0) {
        // Turn off the device
        printf("Turning off device\n");
    } else if (strcmp(command->name, "set_temperature") == 0) {
        // Set the temperature
        printf("Setting temperature to %s\n", command->value);
    } else {
        // Unknown command
        printf("Unknown command: %s\n", command->name);
    }
}

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    command_t commands[MAX_NUM_COMMANDS];
    int num_commands = 0;

    printf("Enter commands in the format 'name value'\n");
    while (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        // Parse the input buffer
        char *token = strtok(input_buffer, " ");
        if (token == NULL) {
            continue;
        }
        strcpy(commands[num_commands].name, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid command: %s\n", commands[num_commands].name);
            continue;
        }
        strcpy(commands[num_commands].value, token);
        num_commands++;

        // Check if we have reached the maximum number of commands
        if (num_commands >= MAX_NUM_COMMANDS) {
            printf("Maximum number of commands reached\n");
            break;
        }
    }

    // Process the commands
    for (int i = 0; i < num_commands; i++) {
        process_command(&commands[i]);
    }

    return 0;
}