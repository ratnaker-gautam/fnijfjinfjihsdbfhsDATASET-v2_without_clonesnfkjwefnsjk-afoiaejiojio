//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

// Define the name of the FIFO
#define FIFO_NAME "magical_messenger"

// Max message size
#define MAX_MSG_SIZE 100

// Function to create a FIFO
void create_fifo() {
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("Failed to create FIFO");
        exit(EXIT_FAILURE);
    }
}

// The Wizard Process
void wizard() {
    int fd;
    char message[MAX_MSG_SIZE];

    fd = open(FIFO_NAME, O_WRONLY);
    
    if (fd == -1) {
        perror("Wizard: Failed to open FIFO for writing");
        exit(EXIT_FAILURE);
    }

    printf("The Wizard is ready to send magical spells!\n");

    while (1) {
        printf("Wizard, enter your spell (type 'exit' to quit): ");
        fgets(message, sizeof(message), stdin);

        // Remove trailing newline character
        message[strcspn(message, "\n")] = 0;

        if (strcmp(message, "exit") == 0) {
            break;
        }

        write(fd, message, strlen(message) + 1);
        printf("Wizard sent: %s\n", message);
    }

    close(fd);
    printf("The Wizard has ceased the spellcasting.\n");
}

// The Apprentice Process
void apprentice() {
    int fd;
    char message[MAX_MSG_SIZE];

    fd = open(FIFO_NAME, O_RDONLY);
    
    if (fd == -1) {
        perror("Apprentice: Failed to open FIFO for reading");
        exit(EXIT_FAILURE);
    }

    printf("The Apprentice is ready to receive magical spells!\n");

    while (1) {
        ssize_t bytesRead = read(fd, message, sizeof(message));
        if (bytesRead > 0) {
            printf("Apprentice received: %s\n", message);
            if (strcmp(message, "exit") == 0) {
                break;
            }
        }
    }

    close(fd);
    printf("The Apprentice has stopped receiving spells.\n");
}

int main() {
    pid_t pid;

    create_fifo();

    // Create a wizard process
    pid = fork();

    if (pid == 0) {
        // Child process, the Wizard
        wizard();
    } else if (pid > 0) {
        // Parent process, the Apprentice
        apprentice();

        // Wait for the Wizard to finish
        wait(NULL);
    } else {
        perror("Failed to fork");
        exit(EXIT_FAILURE);
    }

    // Clean up the FIFO
    unlink(FIFO_NAME);
    return 0;
}