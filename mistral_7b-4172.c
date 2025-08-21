//MISTRAL-7B DATASET v1.0 Category: Interprocess communication ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO_READ "reader_fifo"
#define FIFO_WRITE "writer_fifo"

int main(void) {
    int pid, reader_fd[2], writer_fd[2];
    char *message = "Hello, I'm a message!";
    char read_buffer[100];

    // Create reader FIFO
    mkfifo(FIFO_READ, 0666);

    // Create writer FIFO
    mkfifo(FIFO_WRITE, 0666);

    // Fork a new process
    pid = fork();

    if (pid < 0) {
        // Error occurred
        fprintf(stderr, "Fork Failed\n");
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        // Parent process

        close(writer_fd[0]); // Close reader end of writer pipe
        close(reader_fd[1]); // Close writer end of reader pipe

        // Write message to writer FIFO
        writer_fd[1] = open(FIFO_WRITE, O_WRONLY);
        write(writer_fd[1], message, strlen(message) + 1);
        close(writer_fd[1]);

        // Read message from reader FIFO
        reader_fd[0] = open(FIFO_READ, O_RDONLY);
        read(reader_fd[0], read_buffer, sizeof(read_buffer));
        printf("Parent: Received message: %s\n", read_buffer);
        close(reader_fd[0]);

        // Remove FIFOs
        unlink(FIFO_READ);
        unlink(FIFO_WRITE);

    } else {
        // Child process

        close(reader_fd[1]); // Close writer end of reader pipe
        close(writer_fd[0]); // Close reader end of writer pipe

        // Read message from reader FIFO
        reader_fd[0] = open(FIFO_READ, O_RDONLY);
        read(reader_fd[0], read_buffer, sizeof(read_buffer));
        printf("Child: Received message: %s\n", read_buffer);

        // Write message back to writer FIFO
        writer_fd[1] = open(FIFO_WRITE, O_WRONLY);
        write(writer_fd[1], "Hello, Child!", strlen("Hello, Child!") + 1);
        close(writer_fd[1]);

        // Close reader FIFO
        close(reader_fd[0]);

        // Exit child process
        exit(EXIT_SUCCESS);
    }

    return EXIT_SUCCESS;
}