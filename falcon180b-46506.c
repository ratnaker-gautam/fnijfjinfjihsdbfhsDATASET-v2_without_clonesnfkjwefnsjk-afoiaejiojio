//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <string.h>

#define BUFFER_SIZE 1024

void child_process(int fd);

int main() {
    int fd[2];
    pid_t pid;

    // Create pipe
    if (pipe(fd) == -1) {
        fprintf(stderr, "Pipe failed");
        return 1;
    }

    pid = fork();

    if (pid < 0) { // Error occurred
        fprintf(stderr, "Fork Failed");
        return 1;
    } else if (pid > 0) { // Parent process
        char buffer[BUFFER_SIZE];
        close(fd[0]); // Close reading end in the parent

        // Write to the pipe
        sprintf(buffer, "Hello from parent!");
        write(fd[1], buffer, strlen(buffer));

        // Wait for the child to send a message
        wait(NULL);

        // Read from the pipe
        char read_buffer[BUFFER_SIZE];
        read(fd[1], read_buffer, BUFFER_SIZE);
        printf("Child says: %s\n", read_buffer);

        close(fd[1]); // Close writing end in the parent
    } else { // Child process
        close(fd[1]); // Close writing end in the child

        // Call function to handle communication
        child_process(fd[0]);
    }

    return 0;
}

void child_process(int fd) {
    char buffer[BUFFER_SIZE];

    // Read from the pipe
    read(fd, buffer, BUFFER_SIZE);
    printf("Parent says: %s\n", buffer);

    // Write to the pipe
    sprintf(buffer, "Hello from child!");
    write(fd, buffer, strlen(buffer));
}