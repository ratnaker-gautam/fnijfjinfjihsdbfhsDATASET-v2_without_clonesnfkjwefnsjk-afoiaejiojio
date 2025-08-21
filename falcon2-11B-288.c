//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

void process_viewer() {
    pid_t pid;
    int status;
    int fd;

    if ((pid = fork()) == -1) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process
        close(STDIN_FILENO);
        close(STDOUT_FILENO);
        close(STDERR_FILENO);

        int child_status;
        waitpid(pid, &child_status, 0);
    } else {
        // Parent process
        while (1) {
            pid_t child_pid;

            if ((child_pid = waitpid(-1, &status, WNOHANG)) == -1) {
                perror("waitpid failed");
                exit(EXIT_FAILURE);
            }

            if (WIFEXITED(status)) {
                printf("Process %d exited with status %d\n", child_pid, WEXITSTATUS(status));
            } else if (WIFSIGNALED(status)) {
                printf("Process %d terminated by signal %d\n", child_pid, WTERMSIG(status));
            } else if (WIFSTOPPED(status)) {
                printf("Process %d stopped with signal %d\n", child_pid, WSTOPSIG(status));
            } else {
                printf("Unknown status for process %d\n", child_pid);
            }
        }
    }
}

int main() {
    process_viewer();
    return 0;
}