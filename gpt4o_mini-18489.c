//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO_NAME "my_fifo"
#define BUFFER_SIZE 256

void create_fifo() {
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo failed");
        exit(EXIT_FAILURE);
    }
}

void writer_process() {
    char input[BUFFER_SIZE];
    int fd;

    // Open the FIFO for writing
    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("open failed");
        exit(EXIT_FAILURE);
    }

    printf("Writer process started. Type 'exit' to quit.\n");
    while (1) {
        printf("Enter message: ");
        fgets(input, BUFFER_SIZE, stdin);
        // Remove the newline character
        input[strcspn(input, "\n")] = 0;

        // Send the message
        write(fd, input, strlen(input) + 1); // include null terminator

        if (strcmp(input, "exit") == 0) {
            break; // Exit on input 'exit'
        }
    }

    close(fd);
    printf("Writer process exiting...\n");
}

void reader_process() {
    char buffer[BUFFER_SIZE];
    int fd;

    // Open the FIFO for reading
    fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("open failed");
        exit(EXIT_FAILURE);
    }

    printf("Reader process started. Waiting for messages...\n");
    while (1) {
        // Read messages from the FIFO
        ssize_t bytes_read = read(fd, buffer, BUFFER_SIZE);
        if (bytes_read > 0) {
            printf("Received message: %s\n", buffer);
            if (strcmp(buffer, "exit") == 0) {
                printf("Exit message received. Reader process exiting...\n");
                break;
            }
        }
    }

    close(fd);
}

int main() {
    // Create the FIFO
    create_fifo();

    // Fork the process
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process for reading
        reader_process();
    } else {
        // Parent process for writing
        writer_process();
        wait(NULL); // Wait for child process to finish
    }

    // Clean up: remove the FIFO
    unlink(FIFO_NAME);
    return 0;
}