//Falcon-180B DATASET v1.0 Category: System administration ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024
#define MAX_COMMAND_ARGUMENTS 10

int main() {
    char input_buffer[MAX_LINE_SIZE];
    char *arguments[MAX_COMMAND_ARGUMENTS];
    int num_arguments = 0;
    pid_t child_pid;
    int status;

    printf("Enter a command: ");
    fgets(input_buffer, MAX_LINE_SIZE, stdin);

    // Tokenize the command into arguments
    char *token = strtok(input_buffer, " ");
    while (token!= NULL) {
        arguments[num_arguments++] = token;
        token = strtok(NULL, " ");
    }

    // Fork a child process to execute the command
    child_pid = fork();
    if (child_pid == -1) {
        perror("Fork failed");
        exit(1);
    } else if (child_pid == 0) {
        // Child process
        execvp(arguments[0], arguments);
        perror("Execvp failed");
        exit(1);
    } else {
        // Parent process
        int fd[2];
        if (pipe(fd) == -1) {
            perror("Pipe failed");
            exit(1);
        }
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        close(fd[0]);
        if (write(STDOUT_FILENO, "Enter text to send to child process:\n", 35) == -1) {
            perror("Write failed");
            exit(1);
        }
        while (fgets(input_buffer, MAX_LINE_SIZE, stdin)!= NULL) {
            if (write(STDOUT_FILENO, input_buffer, strlen(input_buffer)) == -1) {
                perror("Write failed");
                exit(1);
            }
        }
        close(STDOUT_FILENO);
        if (waitpid(child_pid, &status, 0) == -1) {
            perror("Waitpid failed");
            exit(1);
        }
        printf("Child process exited with status %d\n", WEXITSTATUS(status));
    }

    return 0;
}