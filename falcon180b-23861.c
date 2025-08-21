//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUF_SIZE 1024

int main() {
    int fd[2]; // file descriptors for communication
    char buffer[BUF_SIZE]; // buffer to hold message
    int bytes_read, bytes_written; // number of bytes read/written

    if (pipe(fd) == -1) { // create pipe
        perror("pipe");
        exit(1);
    }

    printf("Parent process (PID %d) created pipe with file descriptors %d and %d.\n",
           getpid(), fd[0], fd[1]);

    pid_t child_pid = fork(); // create child process

    if (child_pid == -1) { // error
        perror("fork");
        exit(1);
    } else if (child_pid == 0) { // child process
        close(fd[0]); // close reading end
        strcpy(buffer, "Hello from child process!"); // set message
        bytes_written = write(fd[1], buffer, strlen(buffer)); // write message to pipe

        if (bytes_written == -1) { // error
            perror("write");
            exit(1);
        }

        close(fd[1]); // close writing end
        exit(0);
    } else { // parent process
        close(fd[1]); // close writing end
        bytes_read = read(fd[0], buffer, BUF_SIZE); // read message from pipe

        if (bytes_read == -1) { // error
            perror("read");
            exit(1);
        }

        buffer[bytes_read] = '\0'; // null terminate string
        printf("Parent process (PID %d) received message: %s\n",
               getpid(), buffer);

        close(fd[0]); // close reading end
        exit(0);
    }

    return 0;
}