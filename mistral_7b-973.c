//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_INPUT 100
#define PIPE_COUNT 5

void recursive_pipe(int depth, int pipefd[]) {
    pid_t pid;
    int status;
    char input[MAX_INPUT];

    if (depth > 0) {
        for (int i = 0; i < PIPE_COUNT; i++) {
            if (pipe(pipefd + i) < 0) {
                perror("Pipe failed");
                exit(EXIT_FAILURE);
            }
        }

        pid = fork();
        if (pid < 0) {
            perror("Fork failed");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            close(pipefd[0]);

            for (int i = 0; i < PIPE_COUNT - 1; i++) {
                close(pipefd[i + 1]);
                dup2(pipefd[i], i + STDIN_FILENO);
                close(pipefd[i]);
            }

            fgets(input, MAX_INPUT, stdin);
            input[strcspn(input, "\n")] = '\0';
            printf("Child process depth: %d, Input: %s\n", depth, input);

            recursive_pipe(depth - 1, pipefd);
            exit(EXIT_SUCCESS);
        } else {
            wait(&status);
            close(pipefd[PIPE_COUNT - 1]);
        }
    } else {
        char output[MAX_INPUT];

        for (int i = 0; i < PIPE_COUNT; i++) {
            close(pipefd[i]);
        }

        if (wait(NULL) > 0) {
            close(pipefd[0]);
            dup2(pipefd[PIPE_COUNT - 1], STDOUT_FILENO);
            close(pipefd[PIPE_COUNT - 1]);

            fgets(output, MAX_INPUT, stdin);
            printf("Parent process: %s\n", output);
        }
    }
}

int main() {
    int pipefd[PIPE_COUNT];

    recursive_pipe(5, pipefd);

    for (int i = 0; i < PIPE_COUNT; i++) {
        close(pipefd[i]);
    }

    return EXIT_SUCCESS;
}