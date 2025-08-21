//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMMANDS 50
#define MAX_COMMAND_LENGTH 50

// Command structure
typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int frequency;
} Command;

// Function prototypes
void add_command(Command* commands, int num_commands, char* command);
void execute_commands(Command* commands, int num_commands);
int main() {
    Command commands[MAX_COMMANDS];
    int num_commands = 0;

    // Add commands
    add_command(commands, num_commands, "ls");
    add_command(commands, num_commands, "cd /home/user");
    add_command(commands, num_commands, "nano test.txt");

    // Execute commands
    execute_commands(commands, num_commands);

    return 0;
}

// Add a command to the list of commands
void add_command(Command* commands, int num_commands, char* command) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Too many commands.\n");
        return;
    }

    strcpy(commands[num_commands].command, command);
    commands[num_commands].frequency = 0;

    num_commands++;
}

// Execute all commands in the list
void execute_commands(Command* commands, int num_commands) {
    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Check if input matches any commands
        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].frequency++;
                system(commands[i].command);
            }
        }
    }
}