//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_COMMANDS 10

typedef struct {
    char *command;
    bool is_active;
} Command;

int main() {
    Command commands[MAX_COMMANDS];
    int num_commands = 0;

    memset(commands, 0, sizeof(commands));

    while (true) {
        printf("Enter a command (max %d characters): ", MAX_COMMAND_LENGTH);
        char command[MAX_COMMAND_LENGTH];
        fgets(command, sizeof(command), stdin);

        if (strlen(command) == 0) {
            continue;
        }

        if (num_commands >= MAX_COMMANDS) {
            printf("Maximum number of commands reached.\n");
            continue;
        }

        commands[num_commands].command = strdup(command);
        commands[num_commands].is_active = false;
        num_commands++;
    }

    while (true) {
        for (int i = 0; i < num_commands; i++) {
            if (commands[i].is_active) {
                system(commands[i].command);
            }
        }

        printf("Enter a number to activate a command or 0 to exit: ");
        int choice;
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }

        if (choice < 0 || choice >= num_commands) {
            printf("Invalid choice.\n");
            continue;
        }

        commands[choice].is_active =!commands[choice].is_active;
        printf("Command %s %sactive.\n", commands[choice].command, commands[choice].is_active? "" : "de");
    }

    return 0;
}