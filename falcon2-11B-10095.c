//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

int main() {
    pid_t pid;
    char c;
    int status;
    int child;
    int status_pipe[2];
    int i, j, k, l;

    if (pipe(status_pipe) == -1) {
        perror("Error in creating pipe\n");
        exit(1);
    }

    if (fork() == 0) { // Child process
        close(status_pipe[0]);
        dup2(status_pipe[1], STDOUT_FILENO);

        if (fork() == 0) { // Grandchild process
            sleep(10);
            write(STDOUT_FILENO, "I am your grandchild.\n", 27);
            exit(0);
        }
        else {
            sleep(5);
            write(STDOUT_FILENO, "I am your child.\n", 24);
            exit(0);
        }
    }
    else { // Parent process
        close(status_pipe[1]);

        if ((pid = fork()) == 0) { // Child process
            close(status_pipe[0]);
            dup2(status_pipe[1], STDIN_FILENO);

            if (fork() == 0) { // Grandchild process
                write(STDIN_FILENO, "I am your grandchild.\n", 27);
                exit(0);
            }
            else {
                write(STDIN_FILENO, "I am your child.\n", 24);
                exit(0);
            }
        }
        else {
            close(status_pipe[1]);
            read(status_pipe[0], &c, 1);
            printf("I am your parent.\n");
            waitpid(pid, &status, 0);
            printf("Child process exited with status %d\n", status);
            exit(0);
        }
    }
}