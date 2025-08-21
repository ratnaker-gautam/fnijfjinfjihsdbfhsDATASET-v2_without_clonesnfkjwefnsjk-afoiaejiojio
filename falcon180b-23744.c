//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 100
#define NUM_CHILDREN 5
#define NUM_MESSAGES 10

int main() {
    int fd[2]; // file descriptors for pipe
    pid_t childpid[NUM_CHILDREN]; // process IDs for children
    char inputbuffer[BUFFER_SIZE]; // buffer for reading input
    char outputbuffer[BUFFER_SIZE]; // buffer for sending output
    int i, j;

    // create pipe for interprocess communication
    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed\n");
        return 1;
    }

    for (i = 0; i < NUM_CHILDREN; i++) {
        // fork child process
        childpid[i] = fork();

        if (childpid[i] == -1) {
            fprintf(stderr, "Fork failed\n");
            return 1;
        } else if (childpid[i] == 0) {
            // child process
            close(fd[0]); // close reading end of pipe
            dup2(fd[1], STDOUT_FILENO); // duplicate writing end of pipe to stdout
            close(fd[1]); // close writing end of pipe

            // send messages to parent process
            for (j = 0; j < NUM_MESSAGES; j++) {
                sprintf(outputbuffer, "Child %d says: %d\n", getpid(), j);
                write(STDOUT_FILENO, outputbuffer, strlen(outputbuffer));
            }

            exit(0);
        }
    }

    // parent process
    for (i = 0; i < NUM_CHILDREN; i++) {
        close(fd[1]); // close writing end of pipe
    }

    // read messages from child processes
    for (i = 0; i < NUM_CHILDREN; i++) {
        close(fd[0]); // close reading end of pipe
        wait(NULL); // wait for child process to exit
    }

    return 0;
}