//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FIFO_NAME "my_fifo"
#define BUFFER_SIZE 100

void writer_process() {
    int fd;
    char input[BUFFER_SIZE];

    // Open the FIFO for writing
    if ((fd = open(FIFO_NAME, O_WRONLY)) == -1) {
        perror("Failed to open FIFO for writing");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Enter a message to send (or type 'exit' to quit): ");
        fgets(input, BUFFER_SIZE, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // If user types "exit", break the loop
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Write the message to the FIFO
        if (write(fd, input, strlen(input) + 1) == -1) {
            perror("Failed to write to FIFO");
            close(fd);
            exit(EXIT_FAILURE);
        }
    }

    close(fd);
}

void reader_process() {
    int fd;
    char buffer[BUFFER_SIZE];

    // Open the FIFO for reading
    if ((fd = open(FIFO_NAME, O_RDONLY)) == -1) {
        perror("Failed to open FIFO for reading");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Read the message from the FIFO
        if (read(fd, buffer, BUFFER_SIZE) > 0) {
            printf("Received message: %s\n", buffer);
            // If the message is "exit", break the loop
            if (strcmp(buffer, "exit") == 0) {
                break;
            }
        }
    }

    close(fd);
}

int main() {
    // Create the named pipe (FIFO)
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("Failed to create FIFO");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Failed to fork process");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        // Parent process: Writer
        writer_process();
    } else {
        // Child process: Reader
        reader_process();
    }

    // Clean up the FIFO after the processes exit
    unlink(FIFO_NAME);
    return 0;
}