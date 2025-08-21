//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: asynchronous
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PIPE_READ_END  0
#define PIPE_WRITE_END 1

int main(int argc, char **argv) {
    int fds[2];
    pipe(fds);

    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        close(fds[PIPE_READ_END]);
        dup2(fds[PIPE_WRITE_END], STDOUT_FILENO);
        execlp("grep", "grep", argv[1], NULL);
        perror("execlp");
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        // Parent process
        close(fds[PIPE_WRITE_END]);
        struct pollfd pfd = {
            .fd = fds[PIPE_READ_END],
            .events = POLLIN,
        };
        char buffer[1024];
        while (1) {
            int ret = poll(&pfd, 1, -1);
            if (ret < 0) {
                perror("poll");
                exit(EXIT_FAILURE);
            }
            if (ret == 0) {
                continue;
            }
            if (pfd.revents & POLLIN) {
                ssize_t nread = read(fds[PIPE_READ_END], buffer, sizeof(buffer));
                if (nread < 0) {
                    perror("read");
                    exit(EXIT_FAILURE);
                }
                if (nread == 0) {
                    break;
                }
                fwrite(buffer, 1, nread, stdout);
            }
        }
        close(fds[PIPE_READ_END]);
        waitpid(pid, NULL, 0);
    } else {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}