//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

int main() {
    pid_t pid;
    int status;
    int i;

    pid = fork();

    if (pid == 0) {
        printf("Child process started with PID: %d\n", getpid());
        while (1) {
            char buffer[100];
            memset(buffer, 0, sizeof(buffer));
            read(STDIN_FILENO, buffer, sizeof(buffer));
            if (strncmp(buffer, "quit", sizeof("quit")) == 0) {
                break;
            }
            printf("Received: %s\n", buffer);
            write(STDOUT_FILENO, "echo", sizeof("echo"));
            write(STDOUT_FILENO, buffer, strlen(buffer));
            write(STDOUT_FILENO, "\n", 1);
        }
        printf("Child process exiting...\n");
        exit(0);
    }

    while (1) {
        pid = wait(&status);
        printf("Parent process received status: %d from child process %d\n", status, pid);
        if (WIFEXITED(status)) {
            printf("Child process %d exited with status %d\n", pid, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child process %d terminated by signal %d\n", pid, WTERMSIG(status));
        } else {
            printf("Child process %d terminated by an unknown error\n", pid);
        }
        if (WIFSTOPPED(status)) {
            printf("Child process %d stopped by signal %d\n", pid, WSTOPSIG(status));
        }
    }

    return 0;
}