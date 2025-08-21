//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PIPE_NAME "satisfied_pipe"

void print_satisfied_message(void) {
    printf("\nParent process received:\n");
    printf("---------------------------------------------------\n");
}

void read_from_pipe(int fd) {
    char buffer[1024];
    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        write(STDOUT_FILENO, buffer, bytes_read);
    }

    if (bytes_read == -1) {
        perror("Error reading from pipe");
        exit(EXIT_FAILURE);
    }
}

int main(void) {
    int parent_fd[2];
    int child_fd[2];
    pid_t child_pid;

    if (pipe(parent_fd) < 0 || pipe(child_fd) < 0) {
        perror("Error creating pipes");
        exit(EXIT_FAILURE);
    }

    child_pid = fork();

    if (child_pid < 0) {
        perror("Error forking process");
        exit(EXIT_FAILURE);
    } else if (child_pid > 0) { // Parent process
        close(parent_fd[0]); // Close read end of parent pipe
        close(child_fd[1]); // Close write end of child pipe

        print_satisfied_message();
        read_from_pipe(parent_fd[1]);
        close(parent_fd[1]); // Close write end of parent pipe
    } else { // Child process
        close(parent_fd[1]); // Close write end of parent pipe
        close(child_fd[0]); // Close read end of child pipe

        char message[] = "I am satisfied!\n";

        if (write(parent_fd[0], message, sizeof(message)) != sizeof(message)) {
            perror("Error writing to pipe");
            exit(EXIT_FAILURE);
        }

        exit(EXIT_SUCCESS);
    }

    wait(NULL); // Wait for child process to finish

    return EXIT_SUCCESS;
}