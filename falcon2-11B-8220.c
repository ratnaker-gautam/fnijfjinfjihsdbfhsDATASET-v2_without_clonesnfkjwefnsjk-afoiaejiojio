//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: distributed
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int pipe_fd[2];
    int status;

    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        exit(1);
    }

    if (child_pid == 0) {
        close(pipe_fd[0]);

        for (;;) {
            printf("Enter data to send: ");
            fflush(stdout);
            char data[1024];
            fgets(data, sizeof(data), stdin);

            write(pipe_fd[1], data, strlen(data));

            close(pipe_fd[1]);

            if (wait(&status) == -1) {
                perror("wait");
            }
        }
    } else {
        close(pipe_fd[1]);

        for (;;) {
            char data[1024];
            ssize_t bytes_read = read(pipe_fd[0], data, sizeof(data));

            if (bytes_read == -1) {
                perror("read");
                exit(1);
            }

            if (bytes_read == 0) {
                break;
            }

            printf("%s\n", data);

            write(STDOUT_FILENO, data, bytes_read);

            close(pipe_fd[0]);

            if (wait(&status) == -1) {
                perror("wait");
            }
        }
    }

    return 0;
}