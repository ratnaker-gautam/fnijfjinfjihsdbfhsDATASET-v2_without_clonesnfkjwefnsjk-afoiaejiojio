//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: imaginative
// A Basic Unix-like Shell Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 80
#define MAX_ARGS 10

void print_prompt(char *username) {
    printf("%s@shell:~$ ", username);
}

int execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            printf("shell: command not found: %s\n", args[0]);
        }
        exit(0);
    } else if (pid < 0) {
        // Error forking
        perror("fork");
        return -1;
    } else {
        // Parent process
        wait(&status);
        return 0;
    }
}

int main() {
    char line[MAX_LINE];
    char *args[MAX_ARGS];
    char *username = getenv("USER");

    print_prompt(username);
    while (fgets(line, MAX_LINE, stdin) != NULL) {
        // Parse input line into arguments
        int nargs = 0;
        char *token = strtok(line, " ");
        while (token != NULL) {
            args[nargs++] = token;
            token = strtok(NULL, " ");
        }
        args[nargs] = NULL;

        // Execute command
        execute_command(args);
        print_prompt(username);
    }
    return 0;
}