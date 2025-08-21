//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_COMMANDS 100
#define MAX_ARGS 100
#define MAX_COMMAND_LENGTH 100
#define MAX_ARG_LENGTH 100

typedef struct {
    char *command;
    char **args;
    int num_args;
} command_t;

command_t commands[MAX_COMMANDS];
int num_commands = 0;

void add_command(char *command, char **args, int num_args) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Maximum number of commands reached.\n");
        exit(1);
    }

    commands[num_commands].command = strdup(command);
    commands[num_commands].args = args;
    commands[num_commands].num_args = num_args;

    num_commands++;
}

void execute_command(char *command) {
    for (int i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].command, command) == 0) {
            int j;
            for (j = 0; j < commands[i].num_args; j++) {
                printf("%s ", commands[i].args[j]);
            }
            printf("\n");
            return;
        }
    }

    printf("Error: Command not found.\n");
}

int main() {
    srand(time(NULL));

    add_command("echo", (char *[]){"Hello, world!", NULL}, 1);
    add_command("ls", (char *[]){"-l", NULL}, 1);
    add_command("sleep", (char *[]){"5", NULL}, 1);

    int choice;
    while (1) {
        printf("Enter command (0 to exit):\n");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice >= 1 && choice <= 3) {
            execute_command(commands[choice - 1].command);
        } else {
            printf("Error: Invalid command.\n");
        }
    }

    return 0;
}