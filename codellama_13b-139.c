//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MSG_SIZE 1024

int main(int argc, char **argv) {
    int fd1[2];
    int fd2[2];
    char msg1[MSG_SIZE];
    char msg2[MSG_SIZE];

    pipe(fd1);
    pipe(fd2);

    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        close(fd1[1]);
        close(fd2[0]);

        read(fd1[0], msg1, MSG_SIZE);
        printf("Child: Received message from parent: %s\n", msg1);

        sprintf(msg2, "Hello, child!");
        write(fd2[1], msg2, MSG_SIZE);

        close(fd1[0]);
        close(fd2[1]);
    } else {
        // Parent process
        close(fd1[0]);
        close(fd2[1]);

        sprintf(msg1, "Hello, parent!");
        write(fd1[1], msg1, MSG_SIZE);

        read(fd2[0], msg2, MSG_SIZE);
        printf("Parent: Received message from child: %s\n", msg2);

        close(fd1[1]);
        close(fd2[0]);
    }

    return 0;
}