//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
#define MAX_COMMANDS 10
#define MAX_LENGTH 100

typedef struct command {
    char *name;
    void (*func)(void);
} command_t;

command_t commands[MAX_COMMANDS];
int num_commands = 0;

void add_command(char *name, void (*func)(void)) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Too many commands!\n");
        return;
    }
    commands[num_commands].name = name;
    commands[num_commands].func = func;
    num_commands++;
}

void execute_command(char *input) {
    int i;
    char *command;
    char *args[MAX_LENGTH];

    command = strtok(input, " ");
    if (command == NULL) {
        printf("Error: Invalid command!\n");
        return;
    }

    for (i = 0; i < num_commands; i++) {
        if (strcmp(command, commands[i].name) == 0) {
            commands[i].func();
            return;
        }
    }

    printf("Error: Unknown command!\n");
}

void command_hello(void) {
    printf("Hello, World!\n");
}

void command_exit(void) {
    exit(0);
}

int main(int argc, char *argv[]) {
    char input[MAX_LENGTH];

    add_command("hello", command_hello);
    add_command("exit", command_exit);

    while (TRUE) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        execute_command(input);
    }

    return 0;
}