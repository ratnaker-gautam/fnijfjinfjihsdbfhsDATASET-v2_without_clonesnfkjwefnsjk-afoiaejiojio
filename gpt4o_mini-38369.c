//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 100

void print_prompt() {
    printf("☣️ Post-Apocalypse Shell ☣️ - Surviving the Wasteland> ");
}

void parse_command(char *input, char **args) {
    int pos = 0;
    char *token = strtok(input, " \n");

    while (token != NULL) {
        args[pos++] = token;
        token = strtok(NULL, " \n");
    }
    args[pos] = NULL; // Last argument should be null
}

void execute_command(char **args) {
    if (args[0] == NULL) {
        return; // Empty command
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Failed to fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // Child process
        if (execvp(args[0], args) == -1) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
    } else { // Parent process
        wait(NULL); // Waits for the child to finish
    }
}

void handle_exit() {
    printf("Exiting the shell. Stay alive out there!\n");
    exit(EXIT_SUCCESS);
}

void handle_invalid_command() {
    printf("⚠️ Invalid command. The Wasteland is unpredictable...\n");
}

int main() {
    char input[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];

    printf("☣️ Welcome to the Post-Apocalypse Shell ☣️\n");
    printf("Survival Tip: Stay alert and watch for mutants!\n");

    while (1) {
        print_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            continue; // Handle end of file or error
        }

        parse_command(input, args);

        // Handle exit command
        if (strcmp(args[0], "exit") == 0) {
            handle_exit();
        }

        // Execute the command or manage invalid
        if (strcmp(args[0], "") != 0) {
            if (fork() == 0) {
                execute_command(args);
            } else {
                wait(NULL);
            }
        } else {
            handle_invalid_command();
        }
    }

    return 0;
}