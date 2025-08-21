//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 256
#define DELIM " \t\r\n\a"

// Function prototypes
char *my_strtok(char *str, const char *delim);
int execute_command(char **arguments);
void print_prompt(void);
int main(int argc, char *argv[]);

// Global variables
char input_buffer[MAX_COMMAND_LENGTH];
char *token;

// Main function
int main(int argc, char *argv[]) {
    int status;
    int background = 0;
    char *command;

    print_prompt();

    while (1) {
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        command = strtok(input_buffer, DELIM);

        if (command == NULL) {
            continue;
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            token = my_strtok(command, DELIM);

            if (strcmp(token, "bg") == 0) {
                background = 1;
                token = my_strtok(NULL, DELIM);
            }

            if (background) {
                status = system(command);
            } else {
                status = execute_command(token);
            }
        }
    }

    return 0;
}

// Function to execute a command
int execute_command(char **arguments) {
    pid_t pid;
    int status;

    if (arguments[0] == NULL) {
        fprintf(stderr, "Error: No command specified.\n");
        return 1;
    }

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Error: Fork failed.\n");
        return 1;
    } else if (pid == 0) {
        execvp(arguments[0], arguments);
        fprintf(stderr, "Error: %s not found.\n", arguments[0]);
        exit(1);
    } else {
        waitpid(pid, &status, 0);
    }

    return status;
}

// Function to tokenize a string
char *my_strtok(char *str, const char *delim) {
    char *token;

    if (str == NULL) {
        return NULL;
    }

    token = strtok(str, delim);

    return token;
}

// Function to print the prompt
void print_prompt(void) {
    printf("> ");
}