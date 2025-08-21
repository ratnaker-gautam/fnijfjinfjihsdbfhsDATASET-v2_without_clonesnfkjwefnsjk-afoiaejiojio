//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    char *command;
    void (*function)(void);
} Command;

void forward(void) {
    printf("Moving forward\n");
}

void backward(void) {
    printf("Moving backward\n");
}

void left(void) {
    printf("Turning left\n");
}

void right(void) {
    printf("Turning right\n");
}

void stop(void) {
    printf("Stopping\n");
}

Command commands[] = {
    {"forward", forward},
    {"backward", backward},
    {"left", left},
    {"right", right},
    {"stop", stop},
    {NULL, NULL}
};

int main(void) {
    char command[MAX_COMMAND_LENGTH];
    bool running = true;

    while (running) {
        printf("Enter a command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);

        // Remove the newline character from the command
        command[strcspn(command, "\n")] = '\0';

        // Find the command in the list of commands
        Command *cmd = commands;
        while (cmd->command != NULL) {
            if (strcmp(command, cmd->command) == 0) {
                break;
            }
            cmd++;
        }

        // Execute the command
        if (cmd->command != NULL) {
            cmd->function();
        } else {
            printf("Invalid command\n");
        }

        // Check if the user wants to quit
        if (strcmp(command, "quit") == 0) {
            running = false;
        }
    }

    return 0;
}