//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 100

void execute_command(char *command) {
    char *args[MAX_ARGS];
    int i = 0;
    
    // Tokenize the command into arguments
    char *token = strtok(command, " \n");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;  // Null-terminate the argument list

    // Fork a new process to execute the command
    pid_t pid = fork();

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("Romeo: Alas! A command unknown.");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) { // Error forking
        perror("Romeo: The stars themselves conspire.");
    } else { // Parent process
        wait(NULL); // Wait for the child process to finish
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    printf("Juliet's Shell: Enter 'exit' to part ways, sweet prince.\n");
    
    while (1) {
        printf("Romeo> ");
        
        // Read the command
        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("\nJuliet: Thou art leaving so soon...\n");
            break;
        }

        // Remove trailing newline
        command[strcspn(command, "\n")] = 0;

        // Exit condition
        if (strcmp(command, "exit") == 0) {
            printf("Juliet: Farewell, dear Romeo.\n");
            break;
        }

        // Execute the command
        execute_command(command);
    }

    return 0;
}