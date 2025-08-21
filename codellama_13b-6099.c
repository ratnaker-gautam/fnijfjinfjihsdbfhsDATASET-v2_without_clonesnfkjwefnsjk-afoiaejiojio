//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: careful
/*
 * interprocess_communication.c
 *
 *  Created on: May 15, 2022
 *      Author: User
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main() {
    int pipefd[2];
    char buffer[BUFFER_SIZE];

    // Create a pipe
    pipe(pipefd);

    // Fork a child process
    pid_t pid = fork();

    // Parent process
    if (pid > 0) {
        // Close the read end of the pipe
        close(pipefd[0]);

        // Write data to the pipe
        write(pipefd[1], "Hello, world!", 13);

        // Close the write end of the pipe
        close(pipefd[1]);

        // Wait for the child process to terminate
        wait(NULL);
    }

    // Child process
    if (pid == 0) {
        // Close the write end of the pipe
        close(pipefd[1]);

        // Read data from the pipe
        read(pipefd[0], buffer, BUFFER_SIZE);

        // Print the received data
        printf("Received: %s\n", buffer);

        // Close the read end of the pipe
        close(pipefd[0]);

        // Exit the child process
        exit(EXIT_SUCCESS);
    }

    return 0;
}