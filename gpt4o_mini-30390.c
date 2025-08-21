//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_COMMANDS 100
#define MAX_COMMAND_LENGTH 100

void parse_input(char* input, char** commands) {
    char* token = strtok(input, ";");
    int index = 0;
    
    while (token != NULL && index < MAX_NUM_COMMANDS) {
        commands[index++] = token;
        token = strtok(NULL, ";");
    }
    commands[index] = NULL; // NULL terminate the commands array
}

void execute_command(char* command) {
    char* args[MAX_COMMAND_LENGTH];
    char* token = strtok(command, " ");
    int index = 0;
    
    while (token != NULL && index < MAX_COMMAND_LENGTH) {
        args[index++] = token;
        token = strtok(NULL, " ");
    }
    args[index] = NULL; // NULL terminate the args array

    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execution failed");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Fork failed");
    } else {
        // Parent process waits for the child to finish
        wait(NULL);
    }
}

void print_prompt() {
    char cwd[MAX_INPUT_SIZE];
    getcwd(cwd, sizeof(cwd));
    printf("CuriousShell [%s] $ ", cwd);
}

int main() {
    char input[MAX_INPUT_SIZE];
    char* commands[MAX_NUM_COMMANDS];

    printf("Welcome to the CuriousShell! Explore the depths of your system.\n");

    while (1) {
        print_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        // Strip the newline character from the end of the input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting CuriousShell. Farewell!\n");
            break;
        }

        parse_input(input, commands);

        for (int i = 0; commands[i] != NULL; i++) {
            printf("Executing command: %s\n", commands[i]);
            execute_command(commands[i]);
        }
    }

    return 0;
}