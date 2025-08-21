//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_CMD_LENGTH 1024
#define MAX_ARG_LENGTH 100
#define MAX_NUM_ARGS 10

void handle_signal(int signal) {
    if (signal == SIGINT) {
        printf("\nCaught Ctrl+C! Use 'exit' to quit the shell.\n");
    }
}

void parse_command(char *input, char **args) {
    char *token;
    int index = 0;

    token = strtok(input, " \n");
    while (token != NULL && index < MAX_NUM_ARGS - 1) {
        args[index++] = token;
        token = strtok(NULL, " \n");
    }
    args[index] = NULL;  // Null-terminate the array of args
}

void change_directory(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "shell: cd: missing argument\n");
        return;
    }
    if (chdir(args[1]) != 0) {
        perror("shell: cd failed");
    }
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    if (pid == -1) {
        perror("shell: fork failed");
        return;
    }
    if (pid == 0) {  // Child process
        if (execvp(args[0], args) == -1) {
            perror("shell: command not found");
        }
        exit(EXIT_FAILURE);
    } else {  // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

int main() {
    char input[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];

    signal(SIGINT, handle_signal); // Handle Ctrl+C interrupts

    while (1) {
        printf("myshell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nExiting shell.\n");
            break; // Exit on EOF (Ctrl+D)
        }

        parse_command(input, args);

        if (args[0] == NULL) {
            continue;  // Empty input
        }

        if (strcmp(args[0], "cd") == 0) {
            change_directory(args);
            continue;
        } else if (strcmp(args[0], "exit") == 0) {
            printf("Exiting shell.\n");
            break;
        }

        execute_command(args);
    }

    return 0;
}