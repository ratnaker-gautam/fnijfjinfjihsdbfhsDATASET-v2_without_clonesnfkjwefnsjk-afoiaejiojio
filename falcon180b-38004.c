//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 50
#define MAX_COMMAND_LENGTH 100

struct command {
    char *name;
    void (*function)(void);
};

int num_commands = 0;
struct command commands[MAX_COMMANDS];

void add_command(char *name, void (*function)(void)) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Too many commands.\n");
        return;
    }

    commands[num_commands].name = strdup(name);
    commands[num_commands].function = function;

    num_commands++;
}

void execute_command(char *input) {
    char *command_name = strtok(input, " ");

    for (int i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].name, command_name) == 0) {
            commands[i].function();
            return;
        }
    }

    printf("Error: Unknown command.\n");
}

void turn_on_lights(void) {
    printf("Turning on lights...\n");
}

void turn_off_lights(void) {
    printf("Turning off lights...\n");
}

void lock_doors(void) {
    printf("Locking doors...\n");
}

void unlock_doors(void) {
    printf("Unlocking doors...\n");
}

int main(void) {
    add_command("turn on lights", turn_on_lights);
    add_command("turn off lights", turn_off_lights);
    add_command("lock doors", lock_doors);
    add_command("unlock doors", unlock_doors);

    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        execute_command(input);
    }

    return 0;
}