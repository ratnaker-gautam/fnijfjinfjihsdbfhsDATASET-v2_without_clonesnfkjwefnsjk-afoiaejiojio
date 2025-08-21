//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO_PATH "/tmp/my_fifo"
#define BUFFER_SIZE 128

void create_fifo() {
    // Create the FIFO (named pipe)
    if (mkfifo(FIFO_PATH, 0666) == -1) {
        perror("Unable to create FIFO");
        exit(EXIT_FAILURE);
    }
}

void writer_process() {
    char buffer[BUFFER_SIZE];
    int fd;

    // Open the FIFO for writing
    fd = open(FIFO_PATH, O_WRONLY);
    if (fd == -1) {
        perror("Writer: Unable to open FIFO for writing");
        exit(EXIT_FAILURE);
    }

    printf("Writer Process: Type your messages (type 'exit' to quit)\n");

    while (1) {
        printf("> ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character

        // Exit condition
        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        // Write the message to the FIFO
        write(fd, buffer, strlen(buffer) + 1);
    }

    close(fd);
}

void reader_process() {
    char buffer[BUFFER_SIZE];
    int fd;

    // Open the FIFO for reading
    fd = open(FIFO_PATH, O_RDONLY);
    if (fd == -1) {
        perror("Reader: Unable to open FIFO for reading");
        exit(EXIT_FAILURE);
    }

    printf("Reader Process: Waiting for messages...\n");

    while (1) {
        // Read a message from the FIFO
        ssize_t bytesRead = read(fd, buffer, BUFFER_SIZE);
        if (bytesRead > 0) {
            printf("Received: %s\n", buffer);
        } else {
            break; // Close if the writer has exited
        }
    }

    close(fd);
}

int main() {
    pid_t pid;

    // Create FIFO
    create_fifo();

    // Fork the process
    pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process - Reader
        reader_process();
    } else {
        // Parent process - Writer
        writer_process();

        // Wait for the reader to finish
        wait(NULL);
        printf("Writer Process: Finished writing.\n");
    }

    // Clean up FIFO
    unlink(FIFO_PATH);

    return 0;
}