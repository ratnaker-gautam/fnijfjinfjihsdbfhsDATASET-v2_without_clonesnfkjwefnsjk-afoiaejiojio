//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define MAX_MSG_SIZE 100

typedef struct {
    char msg[MAX_MSG_SIZE];
    int msg_len;
} msg_t;

int main() {
    int fd1, fd2;
    char path1[] = "fifo1";
    char path2[] = "fifo2";

    // create FIFOs
    if (mkfifo(path1, 0666) == -1) {
        perror("mkfifo");
        exit(1);
    }

    if (mkfifo(path2, 0666) == -1) {
        perror("mkfifo");
        exit(1);
    }

    // open FIFOs
    fd1 = open(path1, O_RDWR);
    fd2 = open(path2, O_RDWR);

    if (fd1 == -1 || fd2 == -1) {
        perror("open");
        exit(1);
    }

    // fork child process
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // child process
        close(fd1);
        close(fd2);

        char input[MAX_MSG_SIZE];

        while (1) {
            // read message from FIFO1
            int nbytes1 = read(fd1, input, MAX_MSG_SIZE);

            if (nbytes1 <= 0) {
                perror("read");
                exit(1);
            }

            // send message to FIFO2
            write(fd2, input, nbytes1);
        }
    } else {
        // parent process
        close(fd1);

        while (1) {
            // read message from FIFO2
            msg_t msg;
            int nbytes2 = read(fd2, &msg, sizeof(msg_t));

            if (nbytes2 <= 0) {
                perror("read");
                exit(1);
            }

            // print message to stdout
            printf("Received message: %s\n", msg.msg);
        }
    }

    return 0;
}