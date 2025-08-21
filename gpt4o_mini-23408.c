//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Romeo and Juliet
// fifo_romeo_juliet.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#define FIFO_NAME "romeo_juliet_fifo"
#define MESSAGE_SIZE 256

void romeo() {
    int fd;
    char message[MESSAGE_SIZE];

    // Open the FIFO for writing
    fd = open(FIFO_NAME, O_WRONLY);
    if (fd < 0) {
        perror("Failed to open FIFO");
        exit(EXIT_FAILURE);
    }

    // Messages from Romeo to Juliet
    strcpy(message, "O Juliet, my heart is a garden filled with roses.");
    write(fd, message, strlen(message) + 1);
    sleep(1);

    strcpy(message, "But alas! Our families are foes, a tragic reality.");
    write(fd, message, strlen(message) + 1);
    sleep(1);
    
    strcpy(message, "Let us flee from this feud, seek peace, and be united.");
    write(fd, message, strlen(message) + 1);
    
    // Closing the FIFO
    close(fd);
}

void juliet() {
    int fd;
    char message[MESSAGE_SIZE];

    // Open the FIFO for reading
    fd = open(FIFO_NAME, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open FIFO");
        exit(EXIT_FAILURE);
    }

    // Read messages from Romeo
    while (read(fd, message, sizeof(message)) > 0) {
        printf("Juliet receives: %s\n", message);
        sleep(1);
    }

    // Closing the FIFO
    close(fd);
}

int main() {
    // Create the FIFO (named pipe)
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }

    // Fork for Romeo and Juliet processes
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process: Juliet
        sleep(1); // Ensure that Romeo writes first
        juliet();
    } else {
        // Parent process: Romeo
        romeo();
        wait(NULL); // Wait for Juliet to finish
    }
    
    // Cleanup: Remove the FIFO
    unlink(FIFO_NAME);
    
    return 0;
}