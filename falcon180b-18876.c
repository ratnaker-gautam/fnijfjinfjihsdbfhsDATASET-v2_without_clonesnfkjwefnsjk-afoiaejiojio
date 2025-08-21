//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUF_SIZE 1024
#define PATH "/tmp/my_fifo"

int main() {
    int fd[2];
    char buf[BUF_SIZE];
    pid_t child_pid;

    // create FIFO
    if (mkfifo(PATH, 0666) == -1) {
        perror("mkfifo");
        exit(1);
    }

    // open FIFO for reading and writing
    if ((fd[0] = open(PATH, O_RDONLY)) == -1) {
        perror("open");
        exit(1);
    }
    if ((fd[1] = open(PATH, O_WRONLY)) == -1) {
        perror("open");
        exit(1);
    }

    // fork child process
    if ((child_pid = fork()) == -1) {
        perror("fork");
        exit(1);
    } else if (child_pid == 0) {
        // child process
        close(fd[0]);
        while (1) {
            memset(buf, 0, BUF_SIZE);
            ssize_t nbytes = read(fd[1], buf, BUF_SIZE);
            if (nbytes <= 0) {
                perror("read");
                exit(1);
            }
            printf("Child received message: %s\n", buf);
        }
    } else {
        // parent process
        close(fd[1]);
        while (1) {
            fgets(buf, BUF_SIZE, stdin);
            ssize_t nbytes = write(fd[0], buf, strlen(buf));
            if (nbytes <= 0) {
                perror("write");
                exit(1);
            }
        }
    }

    return 0;
}