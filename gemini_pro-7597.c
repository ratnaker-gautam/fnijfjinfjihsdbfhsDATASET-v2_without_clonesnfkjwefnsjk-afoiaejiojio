//GEMINI-pro DATASET v1.0 Category: System administration ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/resource.h>
#include <sys/wait.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    int fd, status;
    char buf[BUFSIZE];
    pid_t child_pid;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Create a pipe for communication between the parent and child processes
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    // Fork a child process to execute the command
    child_pid = fork();
    if (child_pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    } else if (child_pid == 0) {
        // Child process
        close(pipefd[0]); // Close the read end of the pipe
        dup2(pipefd[1], STDOUT_FILENO); // Redirect stdout to the write end of the pipe
        dup2(pipefd[1], STDERR_FILENO); // Redirect stderr to the write end of the pipe
        close(pipefd[1]); // Close the write end of the pipe

        // Execute the command
        execlp(argv[1], argv[1], NULL);
        perror("execlp");
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        close(pipefd[1]); // Close the write end of the pipe
        while ((fd = read(pipefd[0], buf, BUFSIZE)) > 0) {
            // Read the output of the command from the pipe
            write(STDOUT_FILENO, buf, fd);
        }
        close(pipefd[0]); // Close the read end of the pipe
        waitpid(child_pid, &status, 0); // Wait for the child process to terminate
        if (WIFEXITED(status)) {
            printf("Child process exited with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child process terminated by signal %d\n", WTERMSIG(status));
        }
    }

    return EXIT_SUCCESS;
}