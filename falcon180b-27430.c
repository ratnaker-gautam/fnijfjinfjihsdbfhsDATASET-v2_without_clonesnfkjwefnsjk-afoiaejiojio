//Falcon-180B DATASET v1.0 Category: System administration ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

int main(int argc, char **argv) {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command_name;
    char *command_arguments[MAX_ARGUMENTS];
    int argument_count = 0;
    pid_t child_pid;
    int status;

    printf("Enter surrealist commands:\n");

    while (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        command_name = strtok(input_buffer, " ");

        if (command_name == NULL) {
            continue;
        }

        argument_count = 0;

        while ((command_arguments[argument_count] = strtok(NULL, " "))!= NULL) {
            argument_count++;

            if (argument_count >= MAX_ARGUMENTS) {
                break;
            }
        }

        child_pid = fork();

        if (child_pid == 0) {
            execvp(command_name, command_arguments);
            perror("execvp");
            exit(1);
        } else if (child_pid < 0) {
            perror("fork");
            exit(1);
        } else {
            waitpid(child_pid, &status, 0);
        }
    }

    return 0;
}