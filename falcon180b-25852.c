//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int fd1[2];
    int fd2[2];
    pid_t childpid;
    char buffer[1024];

    // Create a pipe
    if(pipe(fd1) == -1 || pipe(fd2) == -1) {
        perror("Pipe Failed");
        return 1;
    }

    // Fork a child process
    childpid = fork();

    if(childpid < 0) { // Error occurred
        perror("Fork Failed");
        return 1;
    } else if(childpid > 0) { // Parent process
        close(fd1[0]);
        close(fd2[1]);
        write(fd1[1], "Hello from Parent\n", strlen("Hello from Parent\n"));
        close(fd1[1]);
        read(fd2[0], buffer, sizeof(buffer));
        printf("Received from Child : %s", buffer);
        close(fd2[0]);
        wait(NULL);
    } else { // Child process
        close(fd1[1]);
        close(fd2[0]);
        read(fd1[0], buffer, sizeof(buffer));
        printf("Received from Parent : %s", buffer);
        close(fd1[0]);
        write(fd2[1], "Hello from Child\n", strlen("Hello from Child\n"));
        close(fd2[1]);
        exit(0);
    }

    return 0;
}