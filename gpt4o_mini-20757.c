//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define DELIMITERS " \n"

void executeCommand(char *input) {
    char *args[MAX_ARG_SIZE]; 
    char *token = strtok(input, DELIMITERS); 
    int i = 0;

    while (token != NULL && i < MAX_ARG_SIZE-1) {
        args[i] = token;
        token = strtok(NULL, DELIMITERS);
        i++;
    }
    args[i] = NULL; 

    if (i == 0) return;

    pid_t pid = fork(); 
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        wait(NULL); 
    }
}

void displayPrompt() {
    printf("simple-shell> ");
}

int main() {
    char input[MAX_INPUT_SIZE];

    while (1) {
        displayPrompt(); 
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) { 
            printf("Exiting shell...\n");
            break; 
        }
        if (strcmp(input, "exit\n") == 0) {
            break; 
        }
        executeCommand(input); 
    }

    return 0;
}