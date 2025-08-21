//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_MESSAGE_SIZE 1024

void parent_process(void);
void child_process(void);

int main() {
    pid_t pid;
    char message[MAX_MESSAGE_SIZE];

    // Create a new process
    pid = fork();
    if (pid < 0) {
        perror("fork() failed");
        return 1;
    }

    // In the parent process, wait for the child to complete
    if (pid > 0) {
        printf("Parent process waiting for child to complete...\n");
        wait(NULL);
    }

    // In the child process, print a message and then exit
    if (pid == 0) {
        printf("Child process: Hello from the child process!\n");
        exit(EXIT_SUCCESS);
    }

    // In the parent process, print the message received from the child
    printf("Parent process: %s\n", message);

    return 0;
}

void parent_process(void) {
    // Create a message buffer
    char message[MAX_MESSAGE_SIZE];

    // Read from the child process's standard output
    read(STDOUT_FILENO, message, MAX_MESSAGE_SIZE);

    // Print the message received from the child
    printf("Parent process: %s\n", message);
}

void child_process(void) {
    // Print a message and then exit
    printf("Child process: Hello from the child process!\n");
    exit(EXIT_SUCCESS);
}