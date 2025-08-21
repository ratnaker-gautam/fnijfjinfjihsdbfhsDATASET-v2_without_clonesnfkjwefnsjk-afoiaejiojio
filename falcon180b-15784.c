//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_COMMAND_ARGS 10
#define MAX_COMMAND_ARG_LENGTH 20

typedef struct {
    char *command;
    void (*function)(int argc, char **argv);
    int num_args;
} command_t;

void turn_on_light(int argc, char **argv) {
    printf("Turning on the light\n");
}

void turn_off_light(int argc, char **argv) {
    printf("Turning off the light\n");
}

void set_brightness(int argc, char **argv) {
    printf("Setting brightness to %s\n", argv[1]);
}

command_t commands[] = {
    {"turn_on_light", turn_on_light, 0},
    {"turn_off_light", turn_off_light, 0},
    {"set_brightness", set_brightness, 1}
};

int num_commands = sizeof(commands) / sizeof(command_t);

void execute_command(char *command) {
    int i;
    for (i = 0; i < num_commands; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            int j;
            char *argv[MAX_COMMAND_ARGS];
            int argc = 0;
            char *token = strtok(command + strlen(commands[i].command) + 1, " ");
            while (token!= NULL) {
                argv[argc++] = token;
                if (argc >= MAX_COMMAND_ARGS) {
                    break;
                }
                token = strtok(NULL, " ");
            }
            commands[i].function(argc, argv);
            return;
        }
    }
    printf("Invalid command\n");
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        execute_command(input);
    }
    return 0;
}