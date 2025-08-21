//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO_NAME "chat_fifo"
#define BUFFER_SIZE 256

void sender_process() {
    int fd;
    char message[BUFFER_SIZE];

    // Create the FIFO if it doesn't exist
    mkfifo(FIFO_NAME, 0666);
    
    printf("Sender: Ready to send messages!\n");

    while (1) {
        printf("Enter message: ");
        fgets(message, BUFFER_SIZE, stdin);
        
        // Remove newline character from the end
        message[strcspn(message, "\n")] = 0;

        // Open the FIFO for writing
        fd = open(FIFO_NAME, O_WRONLY);
        write(fd, message, strlen(message) + 1);
        close(fd);

        if (strcmp(message, "exit") == 0) {
            break; // Exit if the user types "exit"
        }
    }
}

void receiver_process() {
    int fd;
    char message[BUFFER_SIZE];

    printf("Receiver: Waiting for messages...\n");

    while (1) {
        // Open the FIFO for reading
        fd = open(FIFO_NAME, O_RDONLY);
        read(fd, message, BUFFER_SIZE);
        close(fd);
        
        printf("Received: %s\n", message);

        if (strcmp(message, "exit") == 0) {
            break; // Exit if the "exit" message is received.
        }
    }
}

int main() {
    pid_t pid;

    // Create a child process for sender
    pid = fork();

    if (pid == 0) {
        // Child process will run sender
        sender_process();
    } else if (pid > 0) {
        // Parent process will run receiver
        receiver_process();
        
        // Wait for child process to finish
        wait(NULL);
        unlink(FIFO_NAME); // Cleanup the named pipe
    } else {
        // Fork failed
        perror("Fork failed");
        return 1;
    }

    return 0;
}