//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

// Function prototypes
int parse_command(char* command, char* arguments[MAX_ARGUMENTS]);
void execute_command(char* command, char* arguments[MAX_ARGUMENTS]);

// Main function
int main() {
    char input[MAX_COMMAND_LENGTH];
    char* arguments[MAX_ARGUMENTS];
    int num_arguments;

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from end of input
        input[strcspn(input, "\n")] = '\0';

        // Parse command and arguments
        num_arguments = parse_command(input, arguments);

        // Execute command
        execute_command(input, arguments);
    }

    return 0;
}

// Parse command and arguments
int parse_command(char* command, char* arguments[MAX_ARGUMENTS]) {
    char* token = strtok(command, " ");
    int i = 0;

    while (token!= NULL) {
        arguments[i] = token;
        i++;

        if (i >= MAX_ARGUMENTS) {
            printf("Error: Too many arguments\n");
            exit(1);
        }

        token = strtok(NULL, " ");
    }

    return i;
}

// Execute command
void execute_command(char* command, char* arguments[MAX_ARGUMENTS]) {
    if (strcmp(command, "exit") == 0) {
        exit(0);
    } else if (strcmp(command, "cd") == 0) {
        if (chdir(arguments[1])!= 0) {
            printf("Error: Could not change directory\n");
        }
    } else if (strcmp(command, "ls") == 0) {
        system("ls");
    } else {
        printf("Error: Unknown command\n");
    }
}