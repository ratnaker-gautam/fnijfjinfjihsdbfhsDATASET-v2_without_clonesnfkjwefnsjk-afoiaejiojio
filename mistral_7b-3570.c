//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PIPE_SIZE 100

void father(char *input) {
    int fd[2];
    pid_t pid;

    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(EXIT_FAILURE);
    }

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        close(fd[0]); // Close reading end in father process
        write(fd[1], input, strlen(input) + 1); // Write input to pipe
        close(fd[1]);
        wait(NULL); // Wait for child to finish
    } else {
        close(fd[1]); // Close writing end in child process
        char buffer[PIPE_SIZE];
        read(fd[0], buffer, PIPE_SIZE); // Read input from pipe
        printf("Received message from father: %s\n", buffer);
        close(fd[0]);
        exit(EXIT_SUCCESS);
    }
}

void son(void) {
    char buffer[PIPE_SIZE];
    int fd[2];

    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(EXIT_FAILURE);
    }

    close(fd[0]); // Close reading end in son process
    dup2(fd[1], STDOUT_FILENO); // Redirect writing end to standard output

    printf("Son is ready to receive message...\n");

    // Son process will read from standard input and write to pipe
    char input[100];
    fgets(input, sizeof(input), stdin);
    printf("Son received message from father: %s", input);
    write(STDOUT_FILENO, "\n", 1); // Print newline character for father

    close(fd[1]);
    exit(EXIT_SUCCESS);
}

int main() {
    char input[100];

    printf("Father process starts...\n");

    father("Hello, Son! How are you today?\n");

    printf("Father process ends...\n");

    son();

    return 0;
}