//Falcon-180B DATASET v1.0 Category: System administration ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " \t\r\n"

char *split_string(char *str, char delimiter) {
    char *token = strtok(str, delimiter);
    return token;
}

int main() {
    char input_buffer[MAX_COMMAND_LENGTH];
    char *command;
    char *arguments[MAX_ARGUMENTS];
    int num_arguments;
    pid_t pid;
    int status;

    while (1) {
        printf("> ");
        fgets(input_buffer, MAX_COMMAND_LENGTH, stdin);

        command = strtok(input_buffer, DELIM);
        num_arguments = 0;

        while (command!= NULL) {
            arguments[num_arguments] = command;
            num_arguments++;
            command = strtok(NULL, DELIM);
        }

        if (num_arguments == 0) {
            continue;
        }

        pid = fork();

        if (pid == -1) {
            printf("Fork failed\n");
            exit(1);
        } else if (pid == 0) {
            execvp(arguments[0], arguments);
            exit(1);
        } else {
            waitpid(pid, &status, WUNTRACED);
        }
    }

    return 0;
}