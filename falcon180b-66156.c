//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_SIZE 1024

int main(int argc, char *argv[]) {
    int fd[2]; // file descriptors for interprocess communication
    char buffer[MAX_SIZE]; // buffer to store message

    if (pipe(fd) == -1) { // create pipe for interprocess communication
        perror("Pipe Failed");
        exit(EXIT_FAILURE);
    }

    int pid = fork(); // create child process

    if (pid == -1) { // check if child process creation failed
        perror("Fork Failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // child process
        close(fd[0]); // close read end of pipe
        dup2(fd[1], 1); // redirect stdout to write end of pipe
        close(fd[1]); // close write end of pipe

        execlp("ls", "ls", NULL); // execute ls command to list directory contents
        perror("execlp Failed");
        exit(EXIT_FAILURE);
    } else { // parent process
        close(fd[1]); // close write end of pipe
        while (1) { // continuously read from pipe
            memset(buffer, 0, MAX_SIZE); // clear buffer
            int bytes_read = read(fd[0], buffer, MAX_SIZE); // read from pipe

            if (bytes_read <= 0) { // check if end of file reached or error occurred
                break;
            }

            printf("%s", buffer); // print message
        }

        close(fd[0]); // close read end of pipe
    }

    return 0;
}