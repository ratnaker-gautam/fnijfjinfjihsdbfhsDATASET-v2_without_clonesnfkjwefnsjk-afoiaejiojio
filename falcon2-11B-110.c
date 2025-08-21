//Falcon2-11B DATASET v1.0 Category: Basic Unix-like Shell ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 256

int main() {
    char command[MAX_COMMAND_LENGTH];
    char response[MAX_COMMAND_LENGTH];
    char input[MAX_COMMAND_LENGTH];

    printf("Enter a command: ");
    fgets(input, MAX_COMMAND_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove the newline character

    if (strcmp(input, "exit") == 0) {
        printf("Exiting the shell...\n");
        exit(0);
    } else {
        printf("Running command: %s\n", input);

        // Execute the command
        if (system(input) == 0) {
            printf("Command executed successfully.\n");
        } else {
            printf("Error executing command: %s\n", input);
        }
    }

    printf("Enter another command: ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);
    command[strcspn(command, "\n")] = '\0'; // Remove the newline character

    if (strcmp(command, "exit") == 0) {
        printf("Exiting the shell...\n");
        exit(0);
    } else {
        printf("Running command: %s\n", command);

        // Execute the command
        if (system(command) == 0) {
            printf("Command executed successfully.\n");
        } else {
            printf("Error executing command: %s\n", command);
        }
    }

    return 0;
}