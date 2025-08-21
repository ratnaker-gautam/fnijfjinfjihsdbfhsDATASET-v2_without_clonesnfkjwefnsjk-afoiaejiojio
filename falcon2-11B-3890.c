//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define BUF_SIZE 100

int main(int argc, char* argv[]) {

    int parent_pipe[2];
    int child_pipe[2];
    int status;
    int pipe_read[2];
    int pipe_write[2];

    if (pipe(parent_pipe) == -1 || pipe(child_pipe) == -1) {
        perror("Failed to create pipe");
        exit(EXIT_FAILURE);
    }

    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (child_pid == 0) {
        // child process

        close(parent_pipe[0]); // close the parent write end of pipe
        dup2(parent_pipe[1], STDOUT_FILENO); // redirect child's stdout to parent's pipe read end

        if (pipe(pipe_write) == -1 || pipe(pipe_read) == -1) {
            perror("Failed to create pipe");
            exit(EXIT_FAILURE);
        }

        close(parent_pipe[1]); // close the parent read end of pipe

        if (pipe(pipe_write) == -1 || pipe(pipe_read) == -1) {
            perror("Failed to create pipe");
            exit(EXIT_FAILURE);
        }

        close(child_pipe[0]); // close the child write end of pipe
        dup2(child_pipe[1], STDOUT_FILENO); // redirect child's stdout to parent's pipe read end

        printf("Child process %d: Hello from child 1!\n", getpid());
        printf("Child process %d: Hello from child 2!\n", getpid());

        close(pipe_write[0]); // close the child write end of pipe
        close(pipe_read[1]); // close the child read end of pipe

        exit(EXIT_SUCCESS);
    } else {
        // parent process

        close(child_pipe[1]); // close the child write end of pipe
        dup2(child_pipe[0], STDIN_FILENO); // redirect parent's stdin to child's pipe read end

        close(parent_pipe[0]); // close the parent read end of pipe

        if (pipe(pipe_read) == -1 || pipe(pipe_write) == -1) {
            perror("Failed to create pipe");
            exit(EXIT_FAILURE);
        }

        close(child_pipe[0]); // close the child read end of pipe

        if (pipe(pipe_read) == -1 || pipe(pipe_write) == -1) {
            perror("Failed to create pipe");
            exit(EXIT_FAILURE);
        }

        close(parent_pipe[1]); // close the parent write end of pipe

        int fds[2];

        if (pipe(fds) == -1) {
            perror("Failed to create pipe");
            exit(EXIT_FAILURE);
        }

        if (pipe(fds) == -1) {
            perror("Failed to create pipe");
            exit(EXIT_FAILURE);
        }

        if (pipe(fds) == -1) {
            perror("Failed to create pipe");
            exit(EXIT_FAILURE);
        }

        close(fds[1]);

        close(pipe_read[1]);
        close(pipe_write[0]);

        if (pipe(fds) == -1) {
            perror("Failed to create pipe");
            exit(EXIT_FAILURE);
        }

        close(fds[1]);

        close(pipe_read[1]);
        close(pipe_write[0]);

        close(pipe_write[1]);
        close(pipe_read[0]);

        int status;

        while ((status = waitpid(child_pid, &status, 0)) > 0) {

            read(parent_pipe[1], BUF_SIZE, 0);

            write(fds[0], BUF_SIZE, 0);

            close(fds[0]);

            close(fds[1]);
        }

        close(parent_pipe[1]);
        close(child_pipe[1]);

        exit(EXIT_SUCCESS);
    }
}