//Falcon-180B DATASET v1.0 Category: System administration ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " "

int main(int argc, char **argv) {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command;
    char *args[MAX_COMMAND_LENGTH];
    int num_args;
    int i;

    while (1) {
        printf("Enter a command: ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        // Parse command and arguments
        num_args = 0;
        command = strtok(input_buffer, DELIM);
        while (command!= NULL) {
            args[num_args++] = command;
            command = strtok(NULL, DELIM);
        }

        // Execute command
        switch (num_args) {
            case 0:
                printf("Invalid command\n");
                break;
            case 1:
                if (strcmp(args[0], "exit") == 0) {
                    exit(0);
                } else {
                    printf("Invalid command\n");
                }
                break;
            default:
                for (i = 0; i < num_args; i++) {
                    printf("%s ", args[i]);
                }
                printf("\n");
                break;
        }
    }

    return 0;
}