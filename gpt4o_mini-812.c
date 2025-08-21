//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_SIZE 1024
#define MAX_NUM_ARGS 100

void execute_command(char* command) {
    char* args[MAX_NUM_ARGS];
    char* token;
    int i = 0;

    token = strtok(command, " \n");
    while (token != NULL && i < MAX_NUM_ARGS) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL; // Null-terminate the arguments array

    pid_t pid = fork();
    if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) { // Error forking
        perror("Fork failed");
    } else { // Parent process
        wait(NULL); // Wait for child to finish
    }
}

void shell_loop() {
    char command[MAX_COMMAND_SIZE];
    
    while (1) {
        printf("my_shell> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            // Handle end of file or error
            printf("\nExiting shell.\n");
            break;
        }

        // Check for built-in command to exit the shell
        if (strcmp(command, "exit\n") == 0) {
            printf("Exiting shell.\n");
            break;
        }

        execute_command(command);
    }
}

int main() {
    printf("Welcome to My Shell!\n");
    printf("Type 'exit' to quit.\n");
    shell_loop();
    return 0;
}