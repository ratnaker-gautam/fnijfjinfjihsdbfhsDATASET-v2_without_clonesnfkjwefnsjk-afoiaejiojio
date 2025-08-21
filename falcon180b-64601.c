//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_NUM_COMMANDS 100

typedef struct {
    char *command;
    void (*function)(void);
} command_t;

command_t commands[MAX_NUM_COMMANDS];
int num_commands = 0;

void add_command(char *command, void (*function)(void)) {
    if (num_commands >= MAX_NUM_COMMANDS) {
        printf("Sorry, can't add any more commands.\n");
        return;
    }
    commands[num_commands].command = strdup(command);
    commands[num_commands].function = function;
    num_commands++;
}

void execute_command(char *command) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            (*commands[i].function)();
            return;
        }
    }
    printf("Unknown command: %s\n", command);
}

void turn_on_lights() {
    printf("Turning on the lights!\n");
}

void turn_off_lights() {
    printf("Turning off the lights.\n");
}

void lock_door() {
    printf("Locking the door.\n");
}

void unlock_door() {
    printf("Unlocking the door.\n");
}

int main() {
    add_command("turn on lights", turn_on_lights);
    add_command("turn off lights", turn_off_lights);
    add_command("lock door", lock_door);
    add_command("unlock door", unlock_door);

    while (true) {
        char command[MAX_COMMAND_LENGTH];
        printf("Enter a command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        execute_command(command);
    }

    return 0;
}