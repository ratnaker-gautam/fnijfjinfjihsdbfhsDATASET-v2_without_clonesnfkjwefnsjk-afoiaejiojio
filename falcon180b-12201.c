//Falcon-180B DATASET v1.0 Category: System administration ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_SIZE 1024
#define MAX_COMMAND_LENGTH 512
#define DELIM " "


int main() {
    char input_buffer[MAX_LINE_SIZE];
    char *arguments[MAX_COMMAND_LENGTH];
    int num_arguments;
    int status;
    int pid;
    int fd[2];
    char *delimiter = " ";
    char *token;
    int i;
    int j;

    printf("Enter a command: ");
    fgets(input_buffer, MAX_LINE_SIZE, stdin);

    token = strtok(input_buffer, delimiter);
    num_arguments = 0;
    while (token!= NULL) {
        arguments[num_arguments++] = token;
        token = strtok(NULL, delimiter);
    }

    if (num_arguments == 0) {
        printf("No command specified.\n");
        exit(1);
    }

    pipe(fd);

    pid = fork();
    if (pid == 0) {
        // Child process
        close(fd[0]);
        for (i = 0; i < num_arguments; i++) {
            if (strcmp(arguments[i], ">") == 0) {
                char *filename = arguments[i+1];
                int file_fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (file_fd == -1) {
                    fprintf(stderr, "Error: could not create file %s\n", filename);
                    exit(1);
                }
                dup2(file_fd, 1);
                close(file_fd);
            } else if (strcmp(arguments[i], "<") == 0) {
                char *filename = arguments[i+1];
                int file_fd = open(filename, O_RDONLY);
                if (file_fd == -1) {
                    fprintf(stderr, "Error: could not open file %s\n", filename);
                    exit(1);
                }
                dup2(file_fd, 0);
                close(file_fd);
            }
        }
        execvp(arguments[0], arguments);
        fprintf(stderr, "Error: could not execute command '%s'\n", arguments[0]);
        exit(1);
    } else if (pid < 0) {
        fprintf(stderr, "Error: could not fork process\n");
        exit(1);
    } else {
        // Parent process
        close(fd[1]);
        waitpid(pid, &status, 0);
    }

    return 0;
}