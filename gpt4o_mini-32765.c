//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LENGTH 1024
#define MAX_NUM_ARGS 100

void trim_newline(char *string) {
    size_t length = strlen(string);
    if (length > 0 && string[length - 1] == '\n') {
        string[length - 1] = '\0';
    }
}

void parse_command(char *input, char **args) {
    char *token = strtok(input, " ");
    int position = 0;

    while (token != NULL && position < MAX_NUM_ARGS - 1) {
        args[position++] = token;
        token = strtok(NULL, " ");
    }
    args[position] = NULL; // Null-terminate the array
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    if (pid == -1) {
        perror("fork error");
        return;
    }

    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("execution error");
        }
        exit(EXIT_FAILURE);
    } else {
        // In parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void display_prompt() {
    printf("myshell> ");
}

int main() {
    char input[MAX_CMD_LENGTH];
    char *args[MAX_NUM_ARGS];

    while (1) {
        display_prompt();
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("fgets error");
            continue;
        }

        trim_newline(input);
        if (strcmp(input, "exit") == 0) {
            printf("Exiting shell...\n");
            break;
        }

        parse_command(input, args);

        // Handle built-in commands
        if (args[0] != NULL) {
            execute_command(args);
        }
    }

    return 0;
}