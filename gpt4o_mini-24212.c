//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>

#define FIFO_NAME "my_fifo"
#define BUFFER_SIZE 128

void writer_process() {
    int fd;
    char buffer[BUFFER_SIZE];

    // Create the FIFO (named pipe)
    mkfifo(FIFO_NAME, 0666);
    
    printf("Writer process started. Enter numbers to send (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        
        if (strcmp(buffer, "exit") == 0) {
            break;
        }
        
        // Write the input to the FIFO
        fd = open(FIFO_NAME, O_WRONLY);
        write(fd, buffer, strlen(buffer) + 1); // sending null-terminated string
        close(fd);
    }

    // Signal the reader to exit by writing "exit" to the pipe
    fd = open(FIFO_NAME, O_WRONLY);
    write(fd, "exit", strlen("exit") + 1);
    close(fd);
    printf("Writer process exiting...\n");
}

void reader_process() {
    int fd;
    char buffer[BUFFER_SIZE];
    int sum = 0;
    int number;

    printf("Reader process started. Waiting for numbers...\n");

    // Open the FIFO for reading
    fd = open(FIFO_NAME, O_RDONLY);
    
    while (1) {
        read(fd, buffer, BUFFER_SIZE);
        
        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        number = atoi(buffer); // Convert string to integer
        sum += number; // Add to sum
        printf("Received: %d, Current Sum: %d\n", number, sum);
    }

    close(fd);
    printf("Final Sum: %d\n", sum);
    printf("Reader process exiting...\n");
}

int main() {
    pid_t pid;

    // Fork the process to create writer and reader
    pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid > 0) {
        // Parent process: Writer
        writer_process();
    } else {
        // Child process: Reader
        reader_process();
    }

    // Clean up FIFO
    unlink(FIFO_NAME);

    return 0;
}