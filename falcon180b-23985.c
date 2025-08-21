//Falcon-180B DATASET v1.0 Category: System administration ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COMMAND_LENGTH 64
#define MAX_ARGUMENTS 10
#define MAX_ARG_LENGTH 64
#define DELIMITER " \t\r\n"

// Function to split a line into arguments
int split_line(char *line, char **arguments) {
    int count = 0;
    char *token;
    token = strtok(line, DELIMITER);
    while (token!= NULL) {
        arguments[count] = token;
        count++;
        if (count >= MAX_ARGUMENTS) {
            break;
        }
        token = strtok(NULL, DELIMITER);
    }
    arguments[count] = NULL;
    return count;
}

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    char command_buffer[MAX_COMMAND_LENGTH];
    char *arguments[MAX_ARGUMENTS];
    int command_length;
    int argument_count;
    pid_t pid;
    int status;

    printf("Enter commands. Type 'exit' to quit.\n");

    while (1) {
        fgets(input_buffer, MAX_LINE_LENGTH, stdin);
        if (strncmp(input_buffer, "exit", 4) == 0) {
            break;
        }
        command_length = strlen(input_buffer);
        if (command_length >= MAX_COMMAND_LENGTH) {
            printf("Command too long.\n");
            continue;
        }
        strcpy(command_buffer, input_buffer);
        argument_count = split_line(command_buffer, arguments);
        if (argument_count == 0) {
            printf("Invalid command.\n");
            continue;
        }
        pid = fork();
        if (pid == -1) {
            printf("Fork failed: %s\n", strerror(errno));
            continue;
        } else if (pid == 0) {
            // Child process
            execvp(arguments[0], arguments);
            printf("execvp failed: %s\n", strerror(errno));
            exit(1);
        } else {
            // Parent process
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}