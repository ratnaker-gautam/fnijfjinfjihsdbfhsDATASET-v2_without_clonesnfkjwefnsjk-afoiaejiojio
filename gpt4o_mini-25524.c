//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100

void execute_command(char** args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        return;
    } else if (pid == 0) {
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else {
        wait(NULL);
    }
}

void parse_input(char* input, char** args) {
    int i = 0;
    char* token = strtok(input, " \n");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL; // Null-terminate the list of arguments
}

void display_prompt() {
    printf("mysh> ");
}

void shell_loop() {
    char input[MAX_INPUT_SIZE];
    char* args[MAX_ARG_SIZE];
    
    while (1) {
        display_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break; // Exit on Ctrl+D
        }

        if (strcmp(input, "exit\n") == 0) {
            break; // Exit command
        }

        parse_input(input, args);
        if (args[0] != NULL) {
            execute_command(args);
        }
    }
}

int main() {
    printf("Welcome to my custom Unix-like shell!\n");
    shell_loop();
    printf("Exiting shell. Goodbye!\n");
    return 0;
}