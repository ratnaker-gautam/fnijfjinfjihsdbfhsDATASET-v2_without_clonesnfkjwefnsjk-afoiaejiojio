//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_INPUT 1024
#define MAX_OUTPUT 2048

void father(char *input) {
    pid_t pid;
    int fd[2];
    char buffer[MAX_OUTPUT];

    if (pipe(fd) < 0) {
        perror("Error creating pipe");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        perror("Error forking process");
        exit(1);
    }

    if (pid > 0) {
        close(fd[0]); // Close reading end in parent process
        write(fd[1], input, strlen(input) + 1); // Write input to writing end in parent process
        close(fd[1]); // Close writing end in parent process

        wait(NULL); // Wait for child process to finish

        read(fd[0], buffer, MAX_OUTPUT); // Read output from reading end in parent process
        printf("Child said: %s\n", buffer);
        close(fd[0]); // Close reading end in parent process
    } else {
        close(fd[1]); // Close writing end in child process
        dup2(fd[0], STDIN_FILENO); // Make reading end of pipe as standard input for child process
        close(fd[0]); // Close reading end in child process after dup2

        execlp("./child", "child", NULL); // Run child program
        perror("Error executing child");
        exit(1);
    }
}

void child() {
    char buffer[MAX_INPUT];

    read(STDIN_FILENO, buffer, MAX_INPUT); // Read input from standard input
    printf("Father said: %s\n", buffer);

    char command[50] = "echo";
    char *args[3] = {command, "Hello, World!", NULL};

    execvp(command, args); // Run command with given arguments
    perror("Error executing command");
    exit(1);
}

int main() {
    char input[MAX_INPUT];

    printf("Enter something to say to the child process: ");
    fgets(input, MAX_INPUT, stdin); // Read input from user

    father(input);

    return 0;
}