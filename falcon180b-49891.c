//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_LINE_SIZE 1024
#define NUM_PROCESSES 3

int main() {
    int fd[2];
    int child_pid;
    char line[MAX_LINE_SIZE];
    pid_t process_id[NUM_PROCESSES];
    int status;

    // create pipe
    if (pipe(fd) == -1) {
        printf("Pipe failed\n");
        exit(1);
    }

    for (int i = 0; i < NUM_PROCESSES; i++) {
        // fork a new process
        child_pid = fork();

        if (child_pid == -1) {
            printf("Fork failed\n");
            exit(1);
        } else if (child_pid == 0) {
            // child process
            close(fd[0]);
            dup2(fd[1], 1);
            close(fd[1]);

            execlp("process", "process", NULL);

            perror("execlp");
            exit(1);
        } else {
            // parent process
            process_id[i] = child_pid;
            close(fd[1]);
        }
    }

    // read from pipe
    close(fd[0]);
    while (1) {
        read(fd[0], line, MAX_LINE_SIZE);
        printf("Received: %s\n", line);
    }

    return 0;
}