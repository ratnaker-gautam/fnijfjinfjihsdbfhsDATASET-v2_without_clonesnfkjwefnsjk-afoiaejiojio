//MISTRAL-7B DATASET v1.0 Category: Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

#define MAX_LEN 1024
#define NUM_PROCS 5

int main() {
    pid_t pids[NUM_PROCS];
    int fd[2];
    char pipe_name[MAX_LEN];
    char buffer[MAX_LEN];
    int i;

    // Create pipes for inter-process communication
    if (pipe(fd) < 0) {
        perror("Error creating pipe");
        exit(1);
    }

    // Generate unique pipe names for each process
    sprintf(pipe_name, "/tmp/pipe%d%d", getpid(), getpid() % NUM_PROCS);

    // Fork NUM_PROCS processes
    for (i = 0; i < NUM_PROCS; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("Error forking process");
            exit(1);
        }

        if (pids[i] == 0) { // Child process
            close(fd[0]); // Close reading end of pipe
            setsid(); // Detach from terminal and create new session
            dup2(fd[1], STDOUT_FILENO); // Redirect stdout to pipe
            close(fd[1]); // Close writing end of pipe
            execlp("/bin/sh", "sh", NULL); // Run shell
            perror("Error executing shell");
            exit(1);
        }
    }

    // Parent process
    for (i = 0; i < NUM_PROCS; i++) {
        waitpid(pids[i], NULL, 0); // Wait for child to finish
    }

    close(fd[0]); // Close reading end of pipe
    close(fd[1]); // Close writing end of pipe

    // Clean up pipes and exit
    unlink(pipe_name);

    return 0;
}