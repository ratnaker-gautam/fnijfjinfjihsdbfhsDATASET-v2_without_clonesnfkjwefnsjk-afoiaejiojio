//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define FIFO_NAME "royal_fifo"
#define BUFFER_SIZE 100

void create_fifo() {
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("Failed to create FIFO");
        exit(EXIT_FAILURE);
    }
}

void king_process() {
    int fd;
    char *messages[] = {
        "Greetings, loyal vassal! What news dost thou bring?",
        "I require thine assistance to conquer the dragon!",
        "Tis a dark hour, prepare thine armament!",
        "Let us establish a feast in the castle!",
        "Return posthaste with your report!"
    };

    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("King failed to open FIFO");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 5; i++) {
        write(fd, messages[i], strlen(messages[i]) + 1);
        sleep(1);  // To simulate time taken for thoughtful speech
    }

    close(fd);
}

void vassal_process() {
    int fd;
    char buffer[BUFFER_SIZE];

    fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("Vassal failed to open FIFO");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if (read(fd, buffer, sizeof(buffer)) > 0) {
            printf("Vassal hears the King: %s\n", buffer);
        } else {
            break;
        }
    }

    close(fd);
}

int main() {
    pid_t pid;

    create_fifo();

    if ((pid = fork()) == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        // King Process
        king_process();
        wait(NULL);  // Wait for vassal to finish
    } else {
        // Vassal Process
        vassal_process();
        exit(EXIT_SUCCESS);
    }

    // Clean up and remove FIFO
    unlink(FIFO_NAME);
    
    return 0;
}