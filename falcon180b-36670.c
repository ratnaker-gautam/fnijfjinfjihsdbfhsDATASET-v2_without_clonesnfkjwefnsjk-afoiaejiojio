//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main() {
    int fd[2]; // file descriptors for interprocess communication
    char buffer[BUFFER_SIZE]; // buffer for interprocess communication
    pid_t child_pid; // process id of child process

    // create a pipe for interprocess communication
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    // fork a child process
    child_pid = fork();

    if (child_pid == 0) { // child process
        // close the read end of the pipe
        close(fd[0]);

        // write data to the pipe
        strcpy(buffer, "Hello, world!");
        write(fd[1], buffer, strlen(buffer));

        // close the write end of the pipe
        close(fd[1]);

        exit(0);
    } else if (child_pid > 0) { // parent process
        close(fd[1]); // close the write end of the pipe

        // read data from the pipe
        int bytes_read = read(fd[0], buffer, BUFFER_SIZE);

        if (bytes_read == -1) {
            perror("read");
            exit(1);
        }

        // print the data received from the pipe
        printf("Received data: %s\n", buffer);

        // close the read end of the pipe
        close(fd[0]);

        wait(NULL); // wait for child process to exit
    } else { // error forking child process
        perror("fork");
        exit(1);
    }

    return 0;
}