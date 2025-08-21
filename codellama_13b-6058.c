//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARG_LENGTH 64

int main(int argc, char *argv[]) {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARG_LENGTH];
    int argc_temp;
    pid_t pid;

    while (1) {
        printf("$ ");
        fgets(line, MAX_LINE_LENGTH, stdin);

        if (line[0] == 'q' || line[0] == 'Q') {
            break;
        }

        // Tokenize the line
        argc_temp = 0;
        args[argc_temp] = strtok(line, " ");
        while (args[argc_temp] != NULL) {
            argc_temp++;
            args[argc_temp] = strtok(NULL, " ");
        }

        // Fork the process
        pid = fork();
        if (pid == 0) {
            // Child process
            if (execvp(args[0], args) == -1) {
                perror("execvp");
            }
            exit(1);
        } else if (pid > 0) {
            // Parent process
            wait(NULL);
        } else {
            perror("fork");
            exit(1);
        }
    }

    return 0;
}