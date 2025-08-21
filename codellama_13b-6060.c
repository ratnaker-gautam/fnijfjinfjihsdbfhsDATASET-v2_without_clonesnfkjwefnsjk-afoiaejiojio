//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: medieval
/*
 * A Medieval-Style C Shell
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_COMMAND_SIZE 100
#define MAX_ARGUMENTS 10

int main() {
    char command[MAX_COMMAND_SIZE];
    char arguments[MAX_ARGUMENTS][MAX_COMMAND_SIZE];
    int num_arguments = 0;
    int exit_status = 0;

    while (1) {
        printf("> ");
        fgets(command, MAX_COMMAND_SIZE, stdin);

        if (strcmp(command, "exit\n") == 0) {
            break;
        }

        // Parse the command and arguments
        char *token = strtok(command, " ");
        while (token != NULL) {
            strcpy(arguments[num_arguments], token);
            num_arguments++;
            token = strtok(NULL, " ");
        }

        // Execute the command
        switch (fork()) {
            case -1:
                perror("fork");
                exit(EXIT_FAILURE);
            case 0:
                execvp(arguments[0], arguments);
                perror("execvp");
                exit(EXIT_FAILURE);
            default:
                wait(&exit_status);
                if (WIFEXITED(exit_status)) {
                    printf("The command %s exited with status %d\n", arguments[0], WEXITSTATUS(exit_status));
                }
                else {
                    printf("The command %s exited abnormally\n", arguments[0]);
                }
        }
    }

    return 0;
}