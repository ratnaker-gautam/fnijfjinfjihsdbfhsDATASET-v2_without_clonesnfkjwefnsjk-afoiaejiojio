//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO_NAME "message_fifo"
#define BUFFER_SIZE 100

// Function to create the FIFO
void create_fifo() {
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo error");
        exit(EXIT_FAILURE);
    }
}

// Function to sender process
void message_sender() {
    int fd;
    char message[BUFFER_SIZE];

    printf("Message Sender: Type your messages below (type 'exit' to quit).\n");
    
    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("open FIFO for writing error");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Sender: ");
        fgets(message, sizeof(message), stdin);
        
        // Remove trailing newline character if exists
        message[strcspn(message, "\n")] = 0;

        // Exit condition
        if (strcmp(message, "exit") == 0) {
            break;
        }

        write(fd, message, strlen(message) + 1);
    }
    close(fd);
}

// Function to receiver process
void message_receiver() {
    int fd;
    char message[BUFFER_SIZE];

    fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("open FIFO for reading error");
        exit(EXIT_FAILURE);
    }

    printf("Message Receiver: Waiting for messages...\n");

    while (1) {
        if (read(fd, message, sizeof(message)) > 0) {
            // Exit condition on specific message
            if (strcmp(message, "exit") == 0) {
                printf("Receiver shutting down...\n");
                break;
            }
            printf("Received: %s\n", message);
        }
    }

    close(fd);
}

// Entry point of the program
int main(int argc, char *argv[]) {
    // Create the FIFO
    create_fifo();

    // Fork process for sender and receiver
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork error");
        exit(EXIT_FAILURE);
    } 
    else if (pid == 0) {
        // Child process: Run the receiver
        message_receiver();
    } 
    else {
        // Parent process: Run the sender
        message_sender();
    }

    // Clean up the FIFO
    unlink(FIFO_NAME);

    return 0;
}