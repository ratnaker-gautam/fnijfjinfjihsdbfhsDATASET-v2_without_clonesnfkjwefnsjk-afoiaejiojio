//GEMINI-pro DATASET v1.0 Category: System administration ; Style: puzzling
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// A custom system call wrapper that sets the `errno` variable appropriately
#define SYSCALL(func) { int ret = func; if (ret < 0) { errno = -ret; ret = -1; } }

// A simple wrapper for `fork()` that checks for errors
pid_t fork_or_die() {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    return pid;
}

// A simple wrapper for `execve()` that checks for errors
int execve_or_die(const char *path, char **argv, char **envp) {
    int ret = execve(path, argv, envp);
    if (ret < 0) {
        perror("execve");
        exit(1);
    }
    return ret;
}

// A simple wrapper for `pipe()` that checks for errors
int pipe_or_die(int *fd) {
    int ret = pipe(fd);
    if (ret < 0) {
        perror("pipe");
        exit(1);
    }
    return ret;
}

// A simple wrapper for `dup2()` that checks for errors
int dup2_or_die(int oldfd, int newfd) {
    int ret = dup2(oldfd, newfd);
    if (ret < 0) {
        perror("dup2");
        exit(1);
    }
    return ret;
}

// A simple wrapper for `close()` that checks for errors
int close_or_die(int fd) {
    int ret = close(fd);
    if (ret < 0) {
        perror("close");
        exit(1);
    }
    return ret;
}

// The main function
int main(int argc, char **argv) {
    // Check if the user provided enough arguments
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <command> <arguments...>\n", argv[0]);
        exit(1);
    }

    // Create a pipe to communicate between the parent and child processes
    int fd[2];
    SYSCALL(pipe_or_die(fd));

    // Fork a child process
    pid_t pid = fork_or_die();

    // In the child process, redirect stdout to the pipe
    if (pid == 0) {
        SYSCALL(dup2_or_die(fd[1], 1));
        SYSCALL(close_or_die(fd[0]));
        SYSCALL(close_or_die(fd[1]));

        // Execute the given command
        execve_or_die(argv[1], argv + 1, NULL);
    }

    // In the parent process, read the output from the pipe
    else {
        SYSCALL(close_or_die(fd[1]));

        // Read the output from the child process
        char buffer[1024];
        ssize_t bytes_read;
        while ((bytes_read = read(fd[0], buffer, sizeof(buffer))) > 0) {
            // Write the output to stdout
            fwrite(buffer, 1, bytes_read, stdout);
        }

        // Check for errors
        if (bytes_read < 0) {
            perror("read");
            exit(1);
        }

        // Wait for the child process to finish
        int status;
        SYSCALL(waitpid(pid, &status, 0));

        // Check the exit status of the child process
        if (WEXITSTATUS(status) != 0) {
            fprintf(stderr, "The child process exited with status %d\n", WEXITSTATUS(status));
            exit(1);
        }
    }

    return 0;
}