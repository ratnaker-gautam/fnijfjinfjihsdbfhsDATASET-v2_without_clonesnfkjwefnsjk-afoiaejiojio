//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARG_LEN 100
#define MAX_ARG_LIST 100

void prompt() {
    printf("CuriousShell > ");
}

void parse_input(char *input, char **args) {
    char *token;
    int position = 0;

    token = strtok(input, " \n");
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL; // Null-terminate the argument list
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    if (pid == 0) {  // Child process
        if (execvp(args[0], args) == -1) {
            perror("CuriousShell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {  // Error forking
        perror("CuriousShell");
    } else {  // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void handle_exit() {
    printf("CuriousShell: Thank you for using me! Exiting...\n");
    exit(0);
}

void execute_builtin(char **args) {
    if (strcmp(args[0], "exit") == 0) {
        handle_exit();
    } else {
        printf("CuriousShell: command not found: %s\n", args[0]);
    }
}

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_ARG_LIST];

    while (1) {
        prompt(); // Display shell prompt
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            continue;
        }

        // Compare if input is blank
        if (strcmp(input, "\n") == 0) {
            continue;
        }

        parse_input(input, args); // Parse user input

        // Check for built-in commands
        if (strcmp(args[0], "exit") == 0) {
            execute_builtin(args);
        } else {
            execute_command(args); // Execute command
        }
    }

    return 0;
}