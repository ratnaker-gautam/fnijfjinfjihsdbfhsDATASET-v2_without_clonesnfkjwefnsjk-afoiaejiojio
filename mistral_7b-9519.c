//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <fcntl.h>

#define PIPE_SIZE 1024

int main() {
    int fd[2], fd_parent[2];
    pid_t pid_producer, pid_consumer;
    char buffer[PIPE_SIZE];

    // Create a pipe for interprocess communication between parent and child processes
    if (pipe(fd_parent) < 0) {
        perror("Pipe failed");
        exit(EXIT_FAILURE);
    }

    pid_producer = fork();
    if (pid_producer < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid_producer > 0) { // Parent process
        close(fd[0]); // Close read end of pipe
        close(fd[1]); // Close write end of pipe (not needed as it's inherited by child)

        pid_consumer = fork();
        if (pid_consumer < 0) {
            perror("Fork failed");
            exit(EXIT_FAILURE);
        }

        if (pid_consumer > 0) { // First child process (consumer)
            close(fd_parent[0]); // Close read end of pipe to parent
            close(fd_parent[1]); // Close write end of pipe (already closed in parent)

            wait(NULL); // Wait for producer to finish
            close(fd[0]); // Close read end of pipe between producer and consumer
            close(fd[1]); // Close write end of pipe between producer and consumer
        } else { // Second child process (producer)
            close(fd_parent[0]); // Close read end of pipe to parent
            close(fd_parent[1]); // Close write end of pipe to parent

            close(fd[0]); // Close read end of pipe between producer and consumer

            int num;
            while (1) {
                num = rand() % 100 + 1;
                write(fd[1], &num, sizeof(num)); // Write number to pipe
                printf("Producer: Produced %d\n", num);
                sleep(1);
            }
        }
    } else { // In the producer process
        close(fd[0]); // Close read end of pipe between producer and consumer
        close(fd[1]); // Close write end of pipe between producer and consumer

        close(fd_parent[0]); // Close read end of pipe to parent
        close(fd_parent[1]); // Close write end of pipe to parent

        wait(NULL); // Wait for consumer to finish
        exit(EXIT_SUCCESS);
    }

    close(fd[0]); // Close read end of pipe between producer and consumer
    close(fd[1]); // Close write end of pipe between producer and consumer

    close(fd_parent[0]); // Close read end of pipe to parent
    close(fd_parent[1]); // Close write end of pipe to parent

    wait(NULL); // Wait for producer to finish
    wait(NULL); // Wait for consumer to finish

    exit(EXIT_SUCCESS);
}