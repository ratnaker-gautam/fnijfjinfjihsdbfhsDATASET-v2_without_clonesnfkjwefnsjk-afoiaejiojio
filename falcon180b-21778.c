//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_NUM_COMMANDS 10

struct command {
    char *name;
    int (*func)(int, char **);
};

int execute_command(int argc, char **argv) {
    printf("Executing command: %s\n", argv[0]);
    return 0;
}

int main() {
    struct command commands[MAX_NUM_COMMANDS] = {
        {"turn_on", execute_command},
        {"turn_off", execute_command},
        {"set_brightness", execute_command}
    };

    int num_commands = sizeof(commands) / sizeof(commands[0]);

    char input_buffer[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        char *command = strtok(input_buffer, " ");
        if (command == NULL) {
            continue;
        }

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(command, commands[i].name) == 0) {
                int argc = 0;
                char **argv = malloc(sizeof(char *) * 3);
                argv[argc++] = strdup(command);
                char *token = strtok(NULL, " ");
                while (token!= NULL) {
                    argv[argc++] = strdup(token);
                    token = strtok(NULL, " ");
                }
                argv[argc] = NULL;

                commands[i].func(argc, argv);
                free(argv[0]);
                free(argv);
                break;
            }
        }
    }

    return 0;
}