//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_ARGUMENTS 10
#define DELIM " "

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    int argument_count = 0;
    char *delimiter = DELIM;

    printf("Welcome to the Smart Home Automation System!\n");

    while (1) {
        printf("Enter a command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input buffer
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        // Split input buffer into arguments
        char *token = strtok(input_buffer, delimiter);
        while (token!= NULL) {
            arguments[argument_count++] = token;
            token = strtok(NULL, delimiter);
        }

        // Execute command with given arguments
        pid_t pid = fork();
        if (pid == -1) {
            printf("Error: Fork failed.\n");
            continue;
        } else if (pid == 0) {
            if (argument_count == 0) {
                printf("Error: No command specified.\n");
            } else {
                execlp(arguments[0], arguments[0], NULL);
            }
            exit(1);
        } else {
            int status;
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}