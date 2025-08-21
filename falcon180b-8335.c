//Falcon-180B DATASET v1.0 Category: System administration ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define MAX_ARGUMENT_LENGTH 1024

int main(int argc, char *argv[]) {
    char command[MAX_COMMAND_LENGTH];
    char arguments[MAX_ARGUMENTS][MAX_ARGUMENT_LENGTH];
    int num_arguments = 0;
    int argument_length;

    // Prompt user for command
    printf("Enter command: ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);

    // Remove newline character from command
    command[strcspn(command, "\n")] = '\0';

    // Parse arguments
    char *token = strtok(command, " ");
    while (token!= NULL) {
        if (num_arguments >= MAX_ARGUMENTS) {
            printf("Error: Too many arguments.\n");
            return 1;
        }
        strcpy(arguments[num_arguments], token);
        num_arguments++;
        token = strtok(NULL, " ");
    }

    // Execute command
    if (strcmp(command, "ls") == 0) {
        if (num_arguments == 0) {
            system("ls");
        } else {
            argument_length = strlen(arguments[0]);
            if (argument_length > 0 && arguments[0][argument_length - 1]!= '/') {
                strcat(arguments[0], "/");
            }
            system(sprintf("ls %s", arguments[0]));
        }
    } else if (strcmp(command, "cd") == 0) {
        if (num_arguments!= 1) {
            printf("Error: Invalid number of arguments.\n");
            return 1;
        }
        if (chdir(arguments[0])!= 0) {
            printf("Error: Directory not found.\n");
            return 1;
        }
    } else {
        printf("Error: Command not recognized.\n");
        return 1;
    }

    return 0;
}