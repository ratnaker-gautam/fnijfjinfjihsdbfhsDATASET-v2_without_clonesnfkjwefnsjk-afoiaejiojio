//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 80
#define MAX_NUM_COMMANDS 100

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

void turn_on_lights(void) {
    printf("Turning on the lights...\n");
}

void turn_off_lights(void) {
    printf("Turning off the lights...\n");
}

void lock_door(void) {
    printf("Locking the door...\n");
}

void unlock_door(void) {
    printf("Unlocking the door...\n");
}

int add_command(command_t commands[], int num_commands, char *command) {
    int i;
    for (i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].command, command) == 0) {
            return 0;
        }
    }
    if (num_commands >= MAX_NUM_COMMANDS) {
        printf("Error: Too many commands!\n");
        return 0;
    }
    commands[num_commands].command = strdup(command);
    commands[num_commands].function = NULL;
    num_commands++;
    return 1;
}

int execute_command(command_t commands[], int num_commands, char *input) {
    int i;
    for (i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].command, input) == 0) {
            commands[i].function();
            return 1;
        }
    }
    return 0;
}

int main(void) {
    command_t commands[MAX_NUM_COMMANDS];
    int num_commands = 0;

    add_command(commands, num_commands, "turn on lights");
    add_command(commands, num_commands, "turn off lights");
    add_command(commands, num_commands, "lock door");
    add_command(commands, num_commands, "unlock door");

    char input[MAX_COMMAND_LENGTH];
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0'; // Remove newline character
        execute_command(commands, num_commands, input);
    }

    return 0;
}