//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define PIPE_SIZE 1024

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int fd[2], i, status;
    pid_t pid;
    char parent_input[PIPE_SIZE];
    char child_output[PIPE_SIZE];

    if (pipe(fd) < 0) {
        error_exit("pipe");
    }

    pid = fork();

    if (pid < 0) {
        error_exit("fork");
    } else if (pid > 0) { // Parent process
        close(fd[0]); // Close reading end of pipe

        printf("Parent: Enter a string (up to %d characters): ", PIPE_SIZE - 1);
        fgets(parent_input, sizeof(parent_input), stdin);
        parent_input[strcspn(parent_input, "\n")] = '\0'; // Remove newline character

        if (write(fd[1], parent_input, strlen(parent_input)) < 0) {
            error_exit("write");
        }

        close(fd[1]); // Close writing end of pipe

        wait(&status);

        if (WIFEXITED(status)) {
            if (WEXITSTATUS(status) == 0) {
                printf("Parent: Child exited successfully.\n");
            } else {
                printf("Parent: Child exited with error code %d.\n", WEXITSTATUS(status));
            }
        }
    } else { // Child process
        close(fd[1]); // Close writing end of pipe

        memset(child_output, 0, sizeof(child_output));

        if (read(fd[0], child_output, PIPE_SIZE - 1) < 0) {
            error_exit("read");
        }

        printf("Child: Received string: %s\n", child_output);

        if (strcmp(child_output, "quit") == 0) {
            printf("Child: Exiting...\n");
            exit(EXIT_SUCCESS);
        }

        memset(child_output, 0, sizeof(child_output));

        for (i = 0; i < strlen(child_output); i++) {
            child_output[i] = toupper((unsigned char)child_output[i]);
        }

        if (write(STDOUT_FILENO, child_output, strlen(child_output)) < 0) {
            error_exit("write");
        }

        exit(EXIT_SUCCESS);
    }

    return 0;
}