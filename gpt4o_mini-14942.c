//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_LINE 1024
#define MAX_ARGS 100

void handle_sigint(int sig) {
    printf("\nUse 'exit' to leave the shell.\n>");
    fflush(stdout);
}

void parse_input(char *input, char **args) {
    char *token;
    int position = 0;

    token = strtok(input, " \n");
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " \n");
    }
    args[position] = NULL;
}

void execute_command(char **args) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return;
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
        }
        exit(EXIT_FAILURE);
    } else {
        int status;
        waitpid(pid, &status, 0);
    }
}

void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("chdir failed");
    }
}

int main() {
    signal(SIGINT, handle_sigint);
    char input[MAX_LINE];
    char *args[MAX_ARGS];

    while (1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        if (strcmp(input, "exit\n") == 0) {
            exit(EXIT_SUCCESS);
        }

        if (strncmp(input, "cd ", 3) == 0) {
            char *path = input + 3;
            path[strcspn(path, "\n")] = 0; // Remove newline character
            change_directory(path);
            continue;
        }

        parse_input(input, args);
        
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    return 0;
}