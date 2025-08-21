//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 100

void execute_command(char *command);
void parse_command(char *command, char **args);
void change_directory(char *path);
void display_prompt();

int main() {
    char command[MAX_COMMAND_LENGTH];

    while (1) {
        display_prompt();
        
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("fgets error");
            continue;
        }

        // Remove newline character from the end of the command
        command[strcspn(command, "\n")] = 0;

        if (strlen(command) == 0) {
            continue; // Ignore empty commands
        }

        execute_command(command);
    }

    return 0;
}

void display_prompt() {
    printf("myshell> ");
    fflush(stdout); // Flush the output buffer to display the prompt immediately
}

void execute_command(char *command) {
    char *args[MAX_ARGS];
    parse_command(command, args);

    // Exit built-in command
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }

    // Change directory built-in command
    if (strcmp(args[0], "cd") == 0) {
        change_directory(args[1]);
        return;
    }

    pid_t pid = fork();
    
    if (pid == -1) {
        perror("Fork failed");
        return;
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0); // Wait for child process to finish
    }
}

void parse_command(char *command, char **args) {
    char *token;
    int index = 0;

    token = strtok(command, " ");
    while (token != NULL && index < MAX_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }
    args[index] = NULL; // NULL-terminate the array
}

void change_directory(char *path) {
    if (path == NULL) {
        fprintf(stderr, "cd command requires a path argument\n");
        return;
    }

    if (chdir(path) != 0) {
        perror("cd failed");
    }
}