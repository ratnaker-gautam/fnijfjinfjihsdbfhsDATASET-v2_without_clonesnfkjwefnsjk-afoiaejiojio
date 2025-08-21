//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"
#define MAX_ARGUMENTS 50
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

int main(int argc, char **argv) {
    char input[MAX_COMMAND_LENGTH];
    char *token;
    int background = 0;
    int exit_status = EXIT_SUCCESS;
    pid_t child_pid;

    printf("Welcome to the surrealist shell!\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        token = strtok(input, DELIM);
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "exit") == 0) {
            break;
        } else if (strcmp(token, "bg") == 0) {
            background = 1;
        } else if (strcmp(token, "fg") == 0) {
            background = 0;
        } else {
            child_pid = fork();

            if (child_pid == -1) {
                printf("Fork failed.\n");
                exit_status = EXIT_FAILURE;
            } else if (child_pid == 0) {
                if (execvp(token, argv + 1) == -1) {
                    printf("Execvp failed.\n");
                    exit_status = EXIT_FAILURE;
                }
            } else {
                if (background) {
                    printf("[%d]\n", child_pid);
                }
            }
        }
    }

    return exit_status;
}