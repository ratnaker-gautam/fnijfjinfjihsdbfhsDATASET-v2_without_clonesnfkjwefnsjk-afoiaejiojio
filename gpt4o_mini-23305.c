//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

#define FIFO_WRITE "fifo_write"
#define FIFO_READ "fifo_read"
#define BUFFER_SIZE 256

void writer_process() {
    int fd;
    char message[BUFFER_SIZE];

    // Open the FIFO for writing
    fd = open(FIFO_WRITE, O_WRONLY);
    if (fd == -1) {
        perror("Failed to open FIFO for write");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Get input from the user
        printf("Writer: ");
        fgets(message, BUFFER_SIZE, stdin);
        
        // Remove newline character
        message[strcspn(message, "\n")] = 0;

        // Write the message to the FIFO
        write(fd, message, strlen(message) + 1);

        // Exit condition
        if (strcmp(message, "exit") == 0) {
            break;
        }
    }
    
    close(fd);
}

void reader_process() {
    int fd;
    char message[BUFFER_SIZE];

    // Open the FIFO for reading
    fd = open(FIFO_READ, O_RDONLY);
    if (fd == -1) {
        perror("Failed to open FIFO for read");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Read from the FIFO
        read(fd, message, BUFFER_SIZE);

        // Exit condition
        if (strcmp(message, "exit") == 0) {
            break;
        }

        printf("Reader: %s\n", message);
    }

    close(fd);
}

int main() {
    // Create the FIFOs
    mkfifo(FIFO_WRITE, 0666);
    mkfifo(FIFO_READ, 0666);

    // Create a process for the reader
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process: Reader
        reader_process();
    } else {
        // Parent process: Writer
        writer_process();
        
        // Wait for the reader to finish
        wait(NULL);

        // Clean up the FIFOs
        unlink(FIFO_WRITE);
        unlink(FIFO_READ);
    }

    return 0;
}