//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_LINE_SIZE 4096
#define MAX_COMMAND_LENGTH 2048
#define MAX_ARGUMENTS 50
#define DELIM " \t\r\n\a"

int main() {
    char input_line[MAX_LINE_SIZE];
    char *command;
    char *arguments[MAX_ARGUMENTS];
    int num_arguments = 0;
    pid_t child_pid;
    int status;

    while (1) {
        printf("> ");
        fgets(input_line, MAX_LINE_SIZE, stdin);

        command = strtok(input_line, DELIM);
        if (command == NULL) {
            continue;
        }

        num_arguments = 0;
        arguments[num_arguments] = strtok(NULL, DELIM);
        while (arguments[num_arguments]!= NULL && num_arguments < MAX_ARGUMENTS - 1) {
            num_arguments++;
            arguments[num_arguments] = strtok(NULL, DELIM);
        }
        arguments[num_arguments] = NULL;

        child_pid = fork();
        if (child_pid == -1) {
            fprintf(stderr, "Error forking: %s\n", strerror(errno));
        } else if (child_pid == 0) {
            execvp(command, arguments);
            fprintf(stderr, "Error executing command: %s\n", strerror(errno));
            exit(1);
        } else {
            waitpid(child_pid, &status, 0);
        }
    }

    return 0;
}