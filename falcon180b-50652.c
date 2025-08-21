//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define MAX_BUF_SIZE 1024

void create_pipe(int pipefd[2]) {
    if (pipe(pipefd) == -1) {
        fprintf(stderr, "Pipe creation failed\n");
        exit(EXIT_FAILURE);
    }
}

void write_to_pipe(int pipefd[2], char* buf) {
    int nbytes = strlen(buf);
    if (write(pipefd[1], buf, nbytes) == -1) {
        fprintf(stderr, "Write to pipe failed\n");
        exit(EXIT_FAILURE);
    }
}

void read_from_pipe(int pipefd[2], char* buf) {
    int nbytes = 0;
    while (nbytes < MAX_BUF_SIZE) {
        int bytes_read = read(pipefd[0], buf + nbytes, MAX_BUF_SIZE - nbytes);
        if (bytes_read == 0) {
            fprintf(stderr, "End of file reached\n");
            exit(EXIT_FAILURE);
        } else if (bytes_read == -1) {
            fprintf(stderr, "Read from pipe failed\n");
            exit(EXIT_FAILURE);
        }
        nbytes += bytes_read;
    }
}

int main() {
    int pipefd[2];
    char input_buf[MAX_BUF_SIZE];
    char output_buf[MAX_BUF_SIZE];
    create_pipe(pipefd);

    pid_t child_pid = fork();
    if (child_pid == -1) {
        fprintf(stderr, "Fork failed\n");
        exit(EXIT_FAILURE);
    } else if (child_pid == 0) {
        // Child process
        close(pipefd[0]);
        read_from_pipe(pipefd, input_buf);
        printf("Child received: %s\n", input_buf);
        strcpy(output_buf, "Child says hello!");
        write_to_pipe(pipefd, output_buf);
        exit(EXIT_SUCCESS);
    } else {
        // Parent process
        close(pipefd[1]);
        strcpy(input_buf, "Parent says hello!");
        write_to_pipe(pipefd, input_buf);
        read_from_pipe(pipefd, output_buf);
        printf("Parent received: %s\n", output_buf);
        wait(NULL);
    }
    return 0;
}