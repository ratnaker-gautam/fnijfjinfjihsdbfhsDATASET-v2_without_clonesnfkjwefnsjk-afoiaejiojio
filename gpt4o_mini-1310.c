//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAXLINE 1024
#define MAXARGS 128

void execute_command(char **args) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } 
    else if (pid == 0) { // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } 
    else { // Parent process
        wait(NULL); // Wait for the child process to finish
    }
}

void parse_command(char *input, char **args) {
    char *token = strtok(input, " \n");
    int index = 0;

    while (token != NULL && index < MAXARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    
    args[index] = NULL; // NULL terminate the args array
}

void welcome_message() {
    printf("Welcome to Grateful Shell! 🌟\n");
    printf("This shell allows you to execute commands with gratitude.\n");
    printf("Type 'exit' to leave with thanks!\n");
}

void shell_loop() {
    char input[MAXLINE]; // To store command input
    char *args[MAXARGS]; // To store parsed arguments
    
    while (1) {
        printf("grateful-shell> "); // Prompt
        if (fgets(input, MAXLINE, stdin) == NULL) {
            if (feof(stdin)) {
                break; // Exit on Ctrl+D
            } else {
                perror("fgets failed");
                continue;
            }
        }

        // Trim input for safety
        if (strcmp(input, "exit\n") == 0) {
            printf("Thank you for using Grateful Shell! Have a great day! 😊\n");
            exit(EXIT_SUCCESS);
        } 

        parse_command(input, args);
        
        execute_command(args);
    }
}

int main() {
    welcome_message();
    shell_loop();
    return 0;
}