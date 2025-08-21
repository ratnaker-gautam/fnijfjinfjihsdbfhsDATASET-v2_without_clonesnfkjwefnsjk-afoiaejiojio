//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int pipe_fds[2];
    if (pipe(pipe_fds) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {
        // Child process
        close(pipe_fds[0]); // Close write end of pipe
        int read_fd = pipe_fds[1]; // Save read end of pipe
        dup2(read_fd, STDIN_FILENO); // Redirect stdin to read end of pipe
        close(read_fd); // Close read end of pipe

        // Read message from pipe
        char buf[256];
        read(pipe_fds[1], buf, sizeof(buf));
        printf("Child received message: %s\n", buf);

        // Write message to pipe
        close(pipe_fds[0]); // Close write end of pipe
        int write_fd = pipe_fds[1]; // Save write end of pipe
        dup2(write_fd, STDOUT_FILENO); // Redirect stdout to write end of pipe
        close(write_fd); // Close write end of pipe

        // Write message to pipe
        write(pipe_fds[0], "Hello, world!", sizeof("Hello, world!"));

        // Exit child process
        exit(0);
    }

    // Parent process
    close(pipe_fds[1]); // Close read end of pipe
    int write_fd = pipe_fds[0]; // Save write end of pipe
    dup2(write_fd, STDIN_FILENO); // Redirect stdin to write end of pipe
    close(write_fd); // Close write end of pipe

    // Write message to pipe
    write(pipe_fds[0], "Hello, world!", sizeof("Hello, world!"));

    // Read message from pipe
    char buf[256];
    read(pipe_fds[1], buf, sizeof(buf));
    printf("Parent received message: %s\n", buf);

    // Wait for child process to finish
    int status;
    waitpid(pid, &status, 0);

    // Close pipes
    close(pipe_fds[0]);
    close(pipe_fds[1]);

    return 0;
}