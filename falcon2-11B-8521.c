//Falcon2-11B DATASET v1.0 Category: Basic Unix-like Shell ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define BUFF_SIZE 1024

int main(int argc, char *argv[])
{
    // Variables for the command and argument lists
    char *command[BUFF_SIZE], *argument[BUFF_SIZE];
    char buffer[BUFF_SIZE];

    // Get the command and argument lists from the user input
    printf("Enter command: ");
    fgets(buffer, BUFF_SIZE, stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // Remove trailing newline

    int i;
    for (i = 0; buffer[i]; i++) {
        command[i] = buffer + i;
    }
    command[i] = NULL;

    // Get the arguments from the user input
    printf("Enter arguments: ");
    fgets(buffer, BUFF_SIZE, stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // Remove trailing newline

    i = 0;
    for (; buffer[i]; i++) {
        argument[i] = buffer + i;
    }
    argument[i] = NULL;

    // Split the command and argument lists into individual commands
    char *cmd = strtok(command, " ");
    char *arg = strtok(NULL, " ");

    while (cmd!= NULL) {
        // Execute the command
        int status = system(cmd);
        if (status == 0) {
            printf("%s\n", arg);
        } else {
            printf("Error executing '%s': %s\n", cmd, strerror(status));
        }

        // Get the next command and argument
        cmd = strtok(NULL, " ");
        arg = strtok(NULL, " ");
    }

    return 0;
}