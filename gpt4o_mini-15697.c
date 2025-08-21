//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGS 100

void execute_command(char **args);
void parse_input(char *input, char **args);
int is_builtin_command(char **args);
void handle_builtin_command(char **args);
void change_directory(char *path);

int main() {
    char input[MAX_INPUT_SIZE];
    char *args[MAX_NUM_ARGS];

    while (1) {
        printf("myshell> ");
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            perror("fgets failed");
            continue;
        }

        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        // Parse the input into arguments
        parse_input(input, args);

        // Check if input is empty
        if (args[0] == NULL) {
            continue;
        }

        // Check for built-in commands
        if (is_builtin_command(args)) {
            handle_builtin_command(args);
            continue;
        }

        // Fork and execute command
        execute_command(args);
    }

    return 0;
}

void execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("myshell: command not found");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("myshell: fork failed");
    } else {
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void parse_input(char *input, char **args) {
    char *token;
    int position = 0;

    token = strtok(input, " ");
    while (token != NULL) {
        args[position++] = token;
        token = strtok(NULL, " ");
    }
    args[position] = NULL;
}

int is_builtin_command(char **args) {
    if (strcmp(args[0], "exit") == 0 ||
        strcmp(args[0], "cd") == 0) {
        return 1;
    }
    return 0;
}

void handle_builtin_command(char **args) {
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "myshell: cd: missing argument\n");
        } else {
            change_directory(args[1]);
        }
    }
}

void change_directory(char *path) {
    if (chdir(path) != 0) {
        perror("myshell: cd failed");
    }
}