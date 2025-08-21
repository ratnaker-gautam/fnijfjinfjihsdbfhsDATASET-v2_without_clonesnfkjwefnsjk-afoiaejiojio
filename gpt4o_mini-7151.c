//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define FIFO_NAME "romeo_juliet_fifo"
#define BUFFER_SIZE 1024
#define LOVE_BLOSSOM "Oh, sweet Juliet! Our love shall never die!"
#define HEARTBREAK "Romeo, my love! The world conspires against us!"

void romeo() {
    int fd;
    char *message = LOVE_BLOSSOM;

    // Open the FIFO for writing
    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("Romeo: Error opening FIFO");
        exit(EXIT_FAILURE);
    }

    // Send love message
    write(fd, message, strlen(message) + 1);
    printf("Romeo: Writes to Juliet - \"%s\"\n", message);
    
    // Send heartbreak message
    message = HEARTBREAK;
    write(fd, message, strlen(message) + 1);
    printf("Romeo: Writes to Juliet - \"%s\"\n", message);
    
    // Close the FIFO
    close(fd);
}

void juliet() {
    int fd;
    char buffer[BUFFER_SIZE];

    // Open the FIFO for reading
    fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("Juliet: Error opening FIFO");
        exit(EXIT_FAILURE);
    }

    // Read messages
    while (read(fd, buffer, sizeof(buffer)) > 0) {
        printf("Juliet: Receives from Romeo - \"%s\"\n", buffer);
        // Acknowledge the message
        if (strstr(buffer, "die")) {
            printf("Juliet: Oh, my poor heart! Our fate is sealed.\n");
        }
    }

    // Close the FIFO
    close(fd);
}

int main() {
    // Create the FIFO
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("Main: Error creating FIFO");
        exit(EXIT_FAILURE);
    }

    // Fork the process for Romeo
    pid_t pid = fork();
    if (pid < 0) {
        perror("Main: Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process - Romeo
        sleep(1);  // Ensure Juliet is ready to read
        romeo();
        exit(0);
    } else {
        // Parent process - Juliet
        juliet();
        
        // Wait for Romeo to finish
        wait(NULL);
        
        // Clean up
        unlink(FIFO_NAME);
    }

    return 0;
}