//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_LINE_LENGTH 1024
#define BUFFER_SIZE 16 * 1024

void count_words_in_pipe(int read_fd, int write_fd) {
    char buffer[BUFFER_SIZE];
    ssize_t n;
    int words = 0;

    while ((n = read(read_fd, buffer, BUFFER_SIZE)) > 0) {
        char *token = strtok(buffer, " \t\n\r\f");

        while (token != NULL) {
            ++words;
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    if (n < 0) {
        perror("Error reading from pipe");
        exit(EXIT_FAILURE);
    }

    write(write_fd, &words, sizeof(words));
    close(read_fd);
    close(write_fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int pipefd[2];
    pid_t pid;

    if (pipe(pipefd) < 0) {
        perror("Pipe failed");
        exit(EXIT_FAILURE);
    }

    pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        int status;
        int words;

        close(pipefd[0]);
        waitpid(pid, &status, 0);

        if (WIFEXITED(status)) {
            words = WEXITSTATUS(status);
            printf("Word count: %d\n", words);
        } else {
            fprintf(stderr, "Child process terminated by signal %d\n", WTERMSIG(status));
        }
    } else {
        close(pipefd[1]);

        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);

        execlp("wc", "wc", "-w", argv[1], NULL);
        perror("Execlp failed");
        exit(EXIT_FAILURE);
    }

    close(pipefd[1]);

    return EXIT_SUCCESS;
}