//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 100

typedef struct {
    char name[20];
    char *command;
} command_t;

void add_command(command_t *commands, int *num_commands, char *name, char *command) {
    if (*num_commands >= MAX_COMMANDS) {
        fprintf(stderr, "Error: Too many commands.\n");
        exit(1);
    }

    strcpy(commands[*num_commands].name, name);
    commands[*num_commands].command = strdup(command);

    (*num_commands)++;
}

int main(int argc, char *argv[]) {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    add_command(commands, &num_commands, "ls", "ls -l");
    add_command(commands, &num_commands, "cd", "cd $1");
    add_command(commands, &num_commands, "mkdir", "mkdir $1");
    add_command(commands, &num_commands, "touch", "touch $1");

    char input[100];
    while (fgets(input, sizeof(input), stdin)) {
        char *command = strtok(input, " ");
        if (!command) continue;

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(command, commands[i].name) == 0) {
                char *args = strtok(NULL, " ");
                while (args) {
                    char *arg = strtok(args, " ");
                    if (!arg) break;

                    char *replaced_command = strdup(commands[i].command);
                    size_t len = strlen(replaced_command);
                    char *pos = strstr(replaced_command, "$1");
                    if (pos) {
                        memmove(pos + strlen(arg) + 1, pos + 2, len - (pos - replaced_command) - 1);
                        memcpy(pos, arg, strlen(arg));
                    }

                    system(replaced_command);
                    free(replaced_command);

                    args = strtok(NULL, " ");
                }
                break;
            }
        }
    }

    return 0;
}