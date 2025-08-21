//Falcon-180B DATASET v1.0 Category: System administration ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024
#define MAX_COMMAND_SIZE 1024
#define MAX_ARGUMENTS 10
#define DELIMITER " \t\r\n\a"

int main(int argc, char *argv[]) {
    int i, j, k, status;
    char input[MAX_LINE_SIZE];
    char *command, *arguments[MAX_ARGUMENTS];

    printf("Enter commands, one per line. Type 'exit' to quit.\n");

    while (fgets(input, MAX_LINE_SIZE, stdin)!= NULL) {
        if (strcmp(input, "exit") == 0) {
            break;
        }

        command = strtok(input, DELIMITER);

        if (command == NULL) {
            printf("Invalid command.\n");
            continue;
        }

        arguments[0] = command;
        k = 1;

        while ((arguments[k] = strtok(NULL, DELIMITER))!= NULL) {
            k++;

            if (k >= MAX_ARGUMENTS) {
                printf("Too many arguments.\n");
                break;
            }
        }

        status = fork();

        if (status == -1) {
            printf("Fork failed: %s\n", strerror(errno));
        } else if (status == 0) {
            execvp(command, arguments);
            printf("execvp failed: %s\n", strerror(errno));
            exit(1);
        } else {
            waitpid(status, &status, 0);
        }
    }

    return 0;
}