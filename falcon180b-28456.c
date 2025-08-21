//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 512
#define DELIMITER " \t\r\n\a"
#define SEPARATOR " \t\r\n\a"
#define BUFFER_SIZE 1024

int main() {
    char input[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    char delimiter[strlen(DELIMITER)];
    char *token;
    char buffer[BUFFER_SIZE];
    int count = 0;
    int status;

    strcpy(delimiter, DELIMITER);

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        token = strtok(input, delimiter);
        if (token == NULL) {
            continue;
        }

        arguments[count] = token;
        count++;

        while ((token = strtok(NULL, delimiter))!= NULL) {
            if (count >= MAX_ARGUMENTS) {
                break;
            }
            arguments[count] = token;
            count++;
        }

        if (count == 0) {
            continue;
        }

        status = fork();
        if (status == -1) {
            printf("Error forking\n");
            exit(1);
        } else if (status == 0) {
            if (execvp(arguments[0], arguments) == -1) {
                printf("Error executing command\n");
                exit(1);
            }
        } else {
            waitpid(status, NULL, 0);
        }

        count = 0;
    }

    return 0;
}