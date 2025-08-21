//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>

#define MAX_LINE 1024

// Function to create a child process
int create_child(char *name) {
    int fd[2];
    pid_t pid;

    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed");
        exit(EXIT_FAILURE);
    }

    pid = fork();

    if (pid < 0) {
        fprintf(stderr, "Fork Failed");
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        // Parent process
        close(fd[0]);
        write(fd[1], name, strlen(name));
        close(fd[1]);
        wait(NULL);
    } else {
        // Child process
        close(fd[1]);
        char buffer[MAX_LINE];
        read(fd[0], buffer, MAX_LINE);
        printf("Hello, my name is %s\n", buffer);
        close(fd[0]);
        exit(EXIT_SUCCESS);
    }

    return 0;
}

int main() {
    char input[MAX_LINE];

    while (1) {
        printf("Enter your name: ");
        fgets(input, MAX_LINE, stdin);
        create_child(input);
    }

    return 0;
}