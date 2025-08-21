//Falcon-180B DATASET v1.0 Category: System administration ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_COMMAND_LEN 256
#define MAX_ARG_LEN 64

int main(int argc, char **argv) {
    char input_buffer[MAX_LINE_LEN];
    char command_buffer[MAX_COMMAND_LEN];
    char *args[MAX_ARG_LEN];
    char *delimiter = " ";
    int num_args;
    pid_t child_pid;
    int status;
    int i;

    printf("Enter command: ");
    fgets(input_buffer, MAX_LINE_LEN, stdin);

    strcpy(command_buffer, input_buffer);
    num_args = tokenize(command_buffer, args, delimiter);

    if (num_args == 0) {
        printf("Invalid command\n");
        return 1;
    }

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        return 1;
    } else if (child_pid == 0) {
        // Child process
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } else {
        // Parent process
        waitpid(child_pid, &status, 0);
        if (WIFEXITED(status)) {
            printf("Command completed with exit status %d\n", WEXITSTATUS(status));
        } else {
            printf("Command terminated abnormally\n");
        }
    }

    return 0;
}

int tokenize(char *str, char *args[], char *delimiter) {
    char *token;
    int count = 0;

    token = strtok(str, delimiter);
    while (token!= NULL) {
        args[count] = token;
        count++;
        token = strtok(NULL, delimiter);
    }

    return count;
}