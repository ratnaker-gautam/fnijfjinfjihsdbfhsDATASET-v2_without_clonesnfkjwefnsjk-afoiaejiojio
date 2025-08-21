//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_SIZE 100

int main() {
    int fd[2]; // file descriptors for pipe
    char buffer[MAX_SIZE]; // buffer to hold data

    // create pipe
    if (pipe(fd) == -1) {
        printf("Pipe creation failed\n");
        return 1;
    }

    // fork a child process
    pid_t pid = fork();

    // check if fork() was successful
    if (pid == -1) {
        printf("Fork failed\n");
        return 1;
    } else if (pid == 0) { // child process
        // close reading end of pipe
        close(fd[0]);

        // write data to pipe
        strcpy(buffer, "Hello, world!");
        write(fd[1], buffer, strlen(buffer));

        // close writing end of pipe
        close(fd[1]);

        // exit child process
        exit(0);
    } else { // parent process
        // close writing end of pipe
        close(fd[1]);

        // read data from pipe
        int bytes_read = read(fd[0], buffer, MAX_SIZE);

        // check if data was successfully read
        if (bytes_read == -1) {
            printf("Error reading from pipe\n");
            return 1;
        }

        // print data
        printf("Received message: %s\n", buffer);

        // close reading end of pipe
        close(fd[0]);

        // wait for child process to exit
        waitpid(pid, NULL, 0);
    }

    return 0;
}