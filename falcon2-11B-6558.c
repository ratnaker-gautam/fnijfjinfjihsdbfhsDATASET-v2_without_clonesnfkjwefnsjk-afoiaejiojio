//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

void scheduler(int argc, char *argv[]) {
    int pid, status;
    pid_t children[2];

    // Fork two children
    if ((pid = fork()) < 0) {
        fprintf(stderr, "fork() failed\n");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        execvp(argv[1], argv);
    }

    // Parent process
    children[0] = pid;
    waitpid(pid, &status, 0);
    children[1] = waitpid(-1, &status, WNOHANG);

    if (children[0] == -1) {
        fprintf(stderr, "waitpid() failed\n");
        exit(1);
    }

    // Print child process status
    if (WIFEXITED(status)) {
        printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("Child process terminated by signal %d\n", WTERMSIG(status));
    } else {
        printf("Child process terminated abnormally\n");
    }

    // Print second child process status
    if (WIFEXITED(children[1])) {
        printf("Second child process exited with status %d\n", WEXITSTATUS(children[1]));
    } else if (WIFSIGNALED(children[1])) {
        printf("Second child process terminated by signal %d\n", WTERMSIG(children[1]));
    } else {
        printf("Second child process terminated abnormally\n");
    }

    exit(0);
}

int main(int argc, char *argv[]) {
    scheduler(argc, argv);
    return 0;
}