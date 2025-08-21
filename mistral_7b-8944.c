//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>

#define PIPE_COUNT 3
#define BUFFER_SIZE 100

void pipe_dance(void) {
    int pipes[PIPE_COUNT][2]; // array to store pipe descriptors
    pid_t child_pid;
    char buffer[BUFFER_SIZE];
    int i;

    // Initialize pipes
    for (i = 0; i < PIPE_COUNT; ++i) {
        if (pipe(pipes[i]) < 0) {
            perror("Error creating pipe");
            exit(EXIT_FAILURE);
        }
    }

    // First process writes to pipes
    child_pid = fork();
    if (child_pid > 0) { // Parent process
        close(pipes[0][0]); // Close write end of pipe to parent
        close(pipes[PIPE_COUNT - 1][1]); // Close read end of last pipe

        for (i = 0; i < PIPE_COUNT - 1; ++i) { // Write to pipes except last one
            snprintf(buffer, BUFFER_SIZE, "Message %d to process %d\n", i, getpid());
            write(pipes[i][1], buffer, strlen(buffer) + 1);
            close(pipes[i][1]); // Close write end after writing
        }

        wait(NULL); // Wait for child to finish

        for (i = 0; i < PIPE_COUNT; ++i) { // Read from pipes and print results
            ssize_t bytes_read;
            read(pipes[i][0], buffer, BUFFER_SIZE);
            printf("Message received from process %d: %s\n", getpid() ^ 1, buffer);
            close(pipes[i][0]); // Close read end after reading
        }
    } else { // Child process
        int receiver_pipe_index = rand() % (PIPE_COUNT - 1);

        close(pipes[PIPE_COUNT - 1][0]); // Close write end of last pipe
        close(pipes[0][1]); // Close read end of first pipe

        for (i = PIPE_COUNT - 1; i > receiver_pipe_index; --i) { // Close all but last write end
            close(pipes[i][1]);
        }

        close(pipes[receiver_pipe_index][0]); // Close read end of chosen pipe

        // Receive message from previous process and write to next process
        while (read(pipes[receiver_pipe_index][1], buffer, BUFFER_SIZE) > 0) {
            write(pipes[(receiver_pipe_index + 1) % PIPE_COUNT][1], buffer, strlen(buffer) + 1);
        }

        close(pipes[receiver_pipe_index][1]); // Close write end after sending
        exit(EXIT_SUCCESS);
    }
}

int main() {
    pipe_dance();
    return EXIT_SUCCESS;
}