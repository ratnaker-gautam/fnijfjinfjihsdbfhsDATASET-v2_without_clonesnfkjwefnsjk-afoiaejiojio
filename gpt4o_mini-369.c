//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define DELIM " \t\r\n\a"

void executeCommand(char **args);
void handleBuiltIn(char **args);
int isBuiltInCommand(char *cmd);
void showHelp();
void changeDirectory(char **args);
int parseInput(char *input, char **args);

int main() {
    char *input = NULL;
    size_t len = 0;
    char *args[MAX_ARG_SIZE];

    printf("Welcome to My Simple Shell!\nType 'help' for a list of built-in commands.\n");

    while (1) {
        printf("> ");
        if (getline(&input, &len, stdin) == -1) {
            perror("Error reading input");
            continue;
        }

        int argCount = parseInput(input, args);
        if(argCount == 0) {
            continue; // If no command is entered
        }

        if (isBuiltInCommand(args[0])) {
            handleBuiltIn(args);
        } else {
            executeCommand(args);
        }
    }

    free(input);
    return 0;
}

void executeCommand(char **args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == -1) {
        perror("Error creating child process");
        return;
    }

    if (pid == 0) {
        // In child process
        if (execvp(args[0], args) == -1) {
            perror("Error executing command");
        }
        exit(EXIT_FAILURE); // Exit child process
    } else {
        // In parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void handleBuiltIn(char **args) {
    if (strcmp(args[0], "cd") == 0) {
        changeDirectory(args);
    } else if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else if (strcmp(args[0], "help") == 0) {
        showHelp();
    }
}

int isBuiltInCommand(char *cmd) {
    return (strcmp(cmd, "cd") == 0 || strcmp(cmd, "exit") == 0 || strcmp(cmd, "help") == 0);
}

void showHelp() {
    printf("Built-in commands:\n");
    printf("  cd [directory] - Change the current directory\n");
    printf("  exit           - Exit the shell\n");
    printf("  help           - Display this help message\n");
}

void changeDirectory(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("cd error");
        }
    }
}

int parseInput(char *input, char **args) {
    int argCount = 0;
    char *token = strtok(input, DELIM);
    
    while (token != NULL && argCount < MAX_ARG_SIZE - 1) {
        args[argCount++] = token;
        token = strtok(NULL, DELIM);
    }
    args[argCount] = NULL; // Null-terminate the list of arguments

    return argCount;
}