//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO_NAME "chat_pipe"
#define BUFFER_SIZE 100

// Function to write messages into the FIFO
void write_messages() {
    int fd;
    char message[BUFFER_SIZE];

    // Open the FIFO in write mode
    fd = open(FIFO_NAME, O_WRONLY);
    
    // If we cannot open the FIFO, we exit
    if (fd == -1) {
        perror("Error opening the FIFO for writing");
        exit(EXIT_FAILURE);
    }

    // Start writing messages
    for (int i = 0; i < 5; i++) {
        snprintf(message, BUFFER_SIZE, "Message %d: Hello from Writer!", i + 1);
        write(fd, message, strlen(message) + 1);
        sleep(1); // Sleep for a while before sending the next message
    }

    // Inform the reader that writing is done
    snprintf(message, BUFFER_SIZE, "END");
    write(fd, message, strlen(message) + 1);
    
    close(fd);
}

// Function to read messages from the FIFO
void read_messages() {
    int fd;
    char message[BUFFER_SIZE];

    // Open the FIFO in read mode
    fd = open(FIFO_NAME, O_RDONLY);
    
    // If we cannot open the FIFO, we exit
    if (fd == -1) {
        perror("Error opening the FIFO for reading");
        exit(EXIT_FAILURE);
    }

    // Read messages until we receive an "END" signal
    while (1) {
        read(fd, message, BUFFER_SIZE);
        if (strcmp(message, "END") == 0) {
            break; // Stop reading if we receive "END"
        }
        printf("Reader got: %s\n", message);
    }

    close(fd);
}

int main() {
    // Create a named pipe (FIFO)
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo failed");
        exit(EXIT_FAILURE);
    }

    // Fork to create a new process
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        // Parent process: this will be the writer
        write_messages();
        wait(NULL); // Wait for child process to finish
    } else {
        // Child process: this will be the reader
        read_messages();
    }

    // Clean up: remove the FIFO after use
    unlink(FIFO_NAME);
    
    return 0;
}