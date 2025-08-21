//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 10
#define MAX_NUMBERS 100

// Structure to hold data for read and write operations
typedef struct {
    int numbers[BUFFER_SIZE];
    int count;
} Buffer;

// Function to handle cleanup on termination
void cleanup(int sig) {
    printf("Terminating program...\n");
    exit(0);
}

// Function to produce random numbers
void producer(int write_fd) {
    Buffer buffer;
    buffer.count = 0;
    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        if (buffer.count < BUFFER_SIZE) {
            int number = rand() % 100;
            buffer.numbers[buffer.count++] = number;
            printf("Produced: %d\n", number);
        } else {
            // Send full buffer to consumer and reset it
            write(write_fd, &buffer, sizeof(buffer));
            printf("Buffer full, sending to consumer.\n");
            buffer.count = 0;
        }
        sleep(1); // Simulate delay in production
    }
    // Send remaining numbers in buffer
    if (buffer.count > 0) {
        write(write_fd, &buffer, sizeof(buffer));
        printf("Sending remaining numbers to consumer.\n");
    }
    // Signal end of transmission with NULL
    buffer.count = -1; // Use -1 count to indicate end
    write(write_fd, &buffer, sizeof(buffer));
}

// Function to consume numbers
void consumer(int read_fd) {
    Buffer buffer;
    while (1) {
        read(read_fd, &buffer, sizeof(buffer));
        if (buffer.count == -1) { // Check for end of transmission
            printf("No more numbers to consume. Exiting...\n");
            break;
        }
        for (int i = 0; i < buffer.count; i++) {
            printf("Consumed: %d\n", buffer.numbers[i]);
        }
    }
}

int main() {
    signal(SIGINT, cleanup); // Handle termination signal

    int pipe_fds[2]; // File descriptors for the pipe
    if (pipe(pipe_fds) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process - Consumer
        close(pipe_fds[1]); // Close unused write end
        consumer(pipe_fds[0]);
        close(pipe_fds[0]);
    } else {
        // Parent process - Producer
        close(pipe_fds[0]); // Close unused read end
        producer(pipe_fds[1]);
        close(pipe_fds[1]);
        wait(NULL); // Wait for the child to terminate
    }

    printf("Both producer and consumer have finished execution.\n");
    return 0;
}