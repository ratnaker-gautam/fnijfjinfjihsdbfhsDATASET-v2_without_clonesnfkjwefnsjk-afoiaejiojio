//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 128

void print_welcome() {
    printf("🎉 Welcome to CheerfulShell! 🌈\n");
    printf("Your cheerful Unix-like shell awaits. Type 'exit' to leave. 😊\n");
}

void execute_command(char **args) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("Fork failed");
        return;
    }
    if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
        }
        exit(EXIT_FAILURE);
    } else {
        wait(NULL);
    }
}

void parse_input(char *input, char **args) {
    char *token = strtok(input, " \n");
    int position = 0;

    while (token != NULL) {
        args[position] = token;
        position++;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Null-terminate the args array
}

int main() {
    char input[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];

    print_welcome();

    while (1) {
        printf("💻 CheerfulShell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nGoodbye! 👋\n");
            exit(EXIT_SUCCESS);
        }
        
        if (strcmp(input, "exit\n") == 0) {
            printf("🌟 Thank you for using CheerfulShell! See you next time! 🌈\n");
            break;
        }

        parse_input(input, args);
        
        if (args[0] != NULL) {
            execute_command(args);
        } else {
            printf("😕 Oops! It looks like you didn't enter a command.\n");
        }
    }

    return 0;
}