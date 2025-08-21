//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define PROMPT "myshell> "

void execute_command(char** args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("myshell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("myshell");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

void change_directory(char* path) {
    if (chdir(path) != 0) {
        perror("myshell");
    }
}

void parse_input(char* input, char** args) {
    int i = 0;
    char* token = strtok(input, " \n");
    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;
}

void execute_builtin(char** args) {
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            fprintf(stderr, "myshell: cd: missing argument\n");
        } else {
            change_directory(args[1]);
        }
    } else if (strcmp(args[0], "exit") == 0) {
        exit(0);
    } else {
        execute_command(args);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char* args[MAX_ARG_SIZE];
    
    while (1) {
        printf(PROMPT);
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Handle EOF
        }
        parse_input(input, args);
        if (args[0] != NULL) {
            execute_builtin(args);
        }
    }
    return 0;
}