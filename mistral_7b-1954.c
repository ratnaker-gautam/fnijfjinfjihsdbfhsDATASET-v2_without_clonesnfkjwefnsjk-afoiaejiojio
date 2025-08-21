//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define PIPE_SIZE 1024

void father(char* message) {
    int fd[2]; // Create pipe
    pid_t pid;
    char read_buffer[PIPE_SIZE];

    if (pipe(fd) < 0) {
        perror("pipe failed");
        exit(1);
    }

    pid = fork(); // Create child process

    if (pid < 0) { // Error occurred
        perror("fork failed");
        exit(1);
    }

    if (pid > 0) { // Parent process
        close(fd[0]); // Close read end
        write(fd[1], message, strlen(message) + 1); // Write message to pipe
        close(fd[1]); // Close write end

        wait(NULL); // Wait for child process to finish
    } else { // Child process
        close(fd[1]); // Close write end
        ssize_t n;

        while ((n = read(fd[0], read_buffer, PIPE_SIZE)) > 0) {
            printf("Received message: %s\n", read_buffer);
            memset(read_buffer, 0, PIPE_SIZE);
        }

        close(fd[0]); // Close read end
        exit(0);
    }
}

void son(void) {
    char read_buffer[PIPE_SIZE];
    int fd[2];
    pid_t pid;

    if (pipe(fd) < 0) {
        perror("pipe failed");
        exit(1);
    }

    pid = fork();

    if (pid > 0) { // Parent process
        close(fd[1]); // Close write end
        wait(NULL); // Wait for child process to finish
    } else { // Child process
        close(fd[0]); // Close read end
        char* message = "Hello, Father! I'm your excited son!";
        write(fd[1], message, strlen(message) + 1); // Write message to pipe
        close(fd[1]); // Close write end
        exit(0);
    }
}

int main() {
    father("Hello, Son! I'm your excited father!");
    son();
    return 0;
}