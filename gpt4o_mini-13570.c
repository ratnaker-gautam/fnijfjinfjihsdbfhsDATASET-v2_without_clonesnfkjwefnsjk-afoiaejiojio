//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 100

void clear_command(char *command) {
    for (int i = 0; i < MAX_COMMAND_LENGTH; i++) {
        command[i] = '\0';
    }
}

void parse_command(char *input, char **arguments) {
    int position = 0;
    char *token = strtok(input, " \n");
    while (token != NULL) {
        arguments[position++] = token;
        token = strtok(NULL, " \n");
    }
    arguments[position] = NULL;
}

void execute_command(char **arguments) {
    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(arguments[0], arguments) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Fork failed");
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    char *prompt = "shell> ";

    printf("Welcome to the Simple Shell.\n");
    printf("Type 'exit' to leave the shell.\n");

    while (1) {
        printf("%s", prompt);
        clear_command(input);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }
        
        // Remove the trailing newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the shell...\n");
            break;
        }

        parse_command(input, arguments);
        execute_command(arguments);
    }

    return 0;
}