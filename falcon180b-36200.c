//Falcon-180B DATASET v1.0 Category: System administration ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 100
#define COMMAND_LENGTH 64
#define ARGUMENT_LENGTH 128

typedef struct {
    char *command;
    int (*function)(int argc, char **argv);
} command_t;

int execute_command(int argc, char **argv) {
    printf("Executing command: %s\n", argv[0]);
    return 0;
}

int main() {
    command_t commands[MAX_COMMANDS];
    int num_commands = 0;

    commands[num_commands].command = "hello";
    commands[num_commands].function = &execute_command;
    num_commands++;

    char input[COMMAND_LENGTH];
    while (fgets(input, COMMAND_LENGTH, stdin)) {
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        int i;
        for (i = 0; i < num_commands; i++) {
            if (strcmp(token, commands[i].command) == 0) {
                int argc = 1;
                char *argv[ARGUMENT_LENGTH];
                argv[0] = token;

                char *rest = strtok(NULL, " ");
                while (rest!= NULL) {
                    if (argc >= ARGUMENT_LENGTH) {
                        break;
                    }
                    argv[argc++] = rest;
                    rest = strtok(NULL, " ");
                }
                argv[argc] = NULL;

                commands[i].function(argc, argv);
                break;
            }
        }
    }

    return 0;
}