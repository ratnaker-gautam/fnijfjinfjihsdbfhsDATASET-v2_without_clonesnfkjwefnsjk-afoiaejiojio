//Falcon-180B DATASET v1.0 Category: System administration ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n\a"

int main(int argc, char **argv) {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command;
    char *arguments[MAX_ARGUMENTS];
    int num_arguments;
    pid_t child_pid;
    int status;

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        command = strtok(input_buffer, DELIM);
        num_arguments = 0;
        while ((arguments[num_arguments] = strtok(NULL, DELIM))!= NULL) {
            num_arguments++;
        }

        if (num_arguments == 0) {
            printf("Error: No command specified.\n");
            continue;
        }

        child_pid = fork();
        if (child_pid == -1) {
            printf("Error: Failed to fork process.\n");
            continue;
        } else if (child_pid == 0) {
            execvp(command, arguments);
            printf("Error: Failed to execute command.\n");
            exit(EXIT_FAILURE);
        } else {
            waitpid(child_pid, &status, 0);

            if (WIFEXITED(status)) {
                printf("Command exited with status %d.\n", WEXITSTATUS(status));
            } else if (WIFSIGNALED(status)) {
                printf("Command terminated by signal %d.\n", WTERMSIG(status));
            } else {
                printf("Command terminated abnormally.\n");
            }
        }
    }

    return 0;
}