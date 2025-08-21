//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LEN 20
#define MAX_ARGUMENTS 5
#define MAX_ARG_LEN 20

typedef struct {
    char *command;
    void (*func)(int argc, char *argv[]);
} command_t;

void execute_command(int argc, char *argv[]) {
    printf("Executing command: %s\n", argv[0]);
    for (int i = 1; i < argc; i++) {
        printf("  Argument %d: %s\n", i, argv[i]);
    }
}

int main() {
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands].command = "turn_on_light";
    commands[num_commands].func = execute_command;
    num_commands++;

    commands[num_commands].command = "turn_off_light";
    commands[num_commands].func = execute_command;
    num_commands++;

    commands[num_commands].command = "set_temperature";
    commands[num_commands].func = execute_command;
    num_commands++;

    commands[num_commands].command = "lock_door";
    commands[num_commands].func = execute_command;
    num_commands++;

    commands[num_commands].command = "unlock_door";
    commands[num_commands].func = execute_command;
    num_commands++;

    char input[MAX_COMMAND_LEN];
    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LEN, stdin);
        input[strcspn(input, "\n")] = '\0';

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(command, commands[i].command) == 0) {
                int argc = 0;
                char *argv[MAX_ARGUMENTS][MAX_ARG_LEN];
                char *token = strtok(NULL, " ");
                while (token!= NULL && argc < MAX_ARGUMENTS) {
                    strcpy(argv[argc], token);
                    argc++;
                    token = strtok(NULL, " ");
                }

                (*commands[i].func)(argc, argv);
                break;
            }
        }
    }

    return 0;
}