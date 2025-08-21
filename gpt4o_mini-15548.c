//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <signal.h>

#define FIFO_NAME "/tmp/myfifo"
#define BUFFER_SIZE 256
#define MESSAGE_COUNT 10

// Function Declarations
void producer();
void consumer();
void signal_handler(int signum);

// Global variable for controlling the consumer loop
volatile sig_atomic_t keep_running = 1;

// Main function
int main() {
    // Create FIFO if it does not exist
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }

    // Set up signal handler for graceful exit
    signal(SIGINT, signal_handler);

    // Fork the process for producer and consumer
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process: Consumer
        consumer();
    } else {
        // Parent process: Producer
        producer();
        wait(NULL);  // Wait for child process to finish
    }

    // Remove the FIFO
    unlink(FIFO_NAME);
    return 0;
}

// Signal handler to change the state of keep_running
void signal_handler(int signum) {
    keep_running = 0;
}

// Producer function
void producer() {
    int fd;
    char message[BUFFER_SIZE];

    // Open FIFO for writing
    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("Producer: open");
        exit(EXIT_FAILURE);
    }

    printf("Producer: Starting to send messages...\n");
    for (int i = 0; i < MESSAGE_COUNT; i++) {
        snprintf(message, sizeof(message), "Message %d from Producer", i + 1);
        if (write(fd, message, strlen(message) + 1) == -1) {
            perror("Producer: write");
            break;
        }
        printf("Producer: Sent: %s\n", message);
        sleep(1);  // Simulate time taken to produce
    }

    printf("Producer: Finished sending messages.\n");
    
    // Close the FIFO
    close(fd);
}

// Consumer function
void consumer() {
    int fd;
    char message[BUFFER_SIZE];

    // Open FIFO for reading
    fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("Consumer: open");
        exit(EXIT_FAILURE);
    }

    printf("Consumer: Ready to receive messages...\n");
    while (keep_running) {
        ssize_t bytesRead = read(fd, message, sizeof(message));
        if (bytesRead > 0) {
            printf("Consumer: Received: %s\n", message);
        } else if (bytesRead == -1) {
            perror("Consumer: read");
            break;
        } else {
            break; // EOF reached
        }
    }

    printf("Consumer: Finished receiving messages.\n");
    
    // Close the FIFO
    close(fd);
}