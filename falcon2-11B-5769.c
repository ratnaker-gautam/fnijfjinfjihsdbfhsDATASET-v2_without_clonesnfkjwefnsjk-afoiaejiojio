//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>
#define BUF_SIZE 1024
int main() {
    pid_t child_pid, parent_pid;
    int parent_pipe[2], child_pipe[2];
    char buffer[BUF_SIZE];
    char *message = "Hello, parent!\n";
    int status;

    // Create pipes for parent and child
    if (pipe(parent_pipe) == -1 || pipe(child_pipe) == -1) {
        perror("pipe");
        exit(1);
    }

    // Fork child process
    child_pid = fork();
    if (child_pid == 0) {
        // Close unused file descriptors
        close(parent_pipe[0]);
        close(child_pipe[1]);

        // Write message to child pipe
        write(child_pipe[1], message, strlen(message));
        write(child_pipe[1], "\n", 1);
        close(child_pipe[1]);

        // Read message from parent pipe
        read(parent_pipe[0], buffer, BUF_SIZE);
        printf("%s", buffer);

        // Send signal to parent process
        kill(getppid(), SIGTERM);
        exit(0);
    } else {
        // Close unused file descriptors
        close(child_pipe[0]);
        close(parent_pipe[1]);

        // Read message from child pipe
        read(child_pipe[0], buffer, BUF_SIZE);
        printf("%s", buffer);

        // Send signal to child process
        kill(child_pid, SIGTERM);
        close(parent_pipe[0]);
    }
    return 0;
}