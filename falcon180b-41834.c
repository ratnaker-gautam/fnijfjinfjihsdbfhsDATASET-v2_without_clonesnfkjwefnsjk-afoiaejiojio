//Falcon-180B DATASET v1.0 Category: System administration ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

void sig_handler(int signum) {
    switch(signum) {
        case SIGINT:
        case SIGTERM:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Unknown signal %d\n", signum);
    }
}

int main() {
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);

    pid_t pid;
    int fd[2];

    if(pipe(fd) == -1) {
        perror("Pipe Failed");
        exit(1);
    }

    pid = fork();

    if(pid == -1) {
        perror("Fork Failed");
        exit(1);
    }
    else if(pid > 0) {
        close(fd[0]);
        write(fd[1], "Hello World\n", 11);
        close(fd[1]);
        wait(NULL);
    }
    else {
        close(fd[1]);
        char buffer[100];
        read(fd[0], buffer, 100);
        printf("Received: %s\n", buffer);
        close(fd[0]);
    }

    return 0;
}