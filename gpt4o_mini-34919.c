//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_ARG_COUNT 100

void throneRoomGreeting();
void parseInput(char *input, char **args);
void executeCommand(char **args);
void castleCommands();

int main() {
    throneRoomGreeting();
    castleCommands();
    return 0;
}

void throneRoomGreeting() {
    printf("Welcome to the mystical realm of the medieval shell!\n");
    printf("Thou art a brave knight in search of wisdom through commands.\n");
    printf("Speak thy command, and may the winds of fortune favor thee!\n");
}

void parseInput(char *input, char **args) {
    char *token = strtok(input, " \n");
    int index = 0;
    while (token != NULL) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL;
}

void executeCommand(char **args) {
    if (args[0] == NULL) {
        return; // No command entered
    }

    // Fork a new process
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Error in fork");
        return;
    }

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("Error executing command");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        wait(NULL);
    }
}

void castleCommands() {
    char input[MAX_COMMAND_LENGTH];
    char *args[MAX_ARG_COUNT];

    while (1) {
        printf("\nThou art in thy castle! Enter thy command (enter 'exit' to leave): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Handle EOF
        }

        // Exiting the shell
        if (strcmp(input, "exit\n") == 0) {
            printf("Farewell noble knight! Until we meet again.\n");
            break;
        }

        // Parse the command input into arguments
        parseInput(input, args);

        // Execute the command
        executeCommand(args);
    }
}