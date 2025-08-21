//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

#define FIFO1 "/tmp/fifo1"
#define FIFO2 "/tmp/fifo2"
#define BUFFER_SIZE 256

void investigatorProcess() {
    int fd;
    char clue[BUFFER_SIZE];

    // Open the first FIFO for writing
    mkfifo(FIFO1, 0666);
    fd = open(FIFO1, O_WRONLY);

    // Sending clues to Sherlock Holmes
    for (int i = 1; i <= 5; i++) {
        snprintf(clue, sizeof(clue), "Clue %d: The butler was in the library.", i);
        write(fd, clue, strlen(clue) + 1);

        // Sleep to simulate time taken for finding clues
        sleep(1);
    }

    // Sending termination message
    snprintf(clue, sizeof(clue), "END");
    write(fd, clue, strlen(clue) + 1);

    close(fd);
}

void sherlockHolmesProcess() {
    int fd;
    char clue[BUFFER_SIZE];

    // Open the second FIFO for reading
    mkfifo(FIFO2, 0666);
    fd = open(FIFO2, O_RDONLY);

    printf("Sherlock Holmes is now awaiting clues...\n");

    // Reading and deducing from clues
    while (1) {
        read(fd, clue, sizeof(clue));
        if (strcmp(clue, "END") == 0) {
            printf("Investigation concluded. Exiting...\n");
            break;
        }
        printf("Sherlock Holmes received: %s\n", clue);
        printf("Deduction: The butler must have a significant role in this case...\n\n");
    }

    close(fd);
}

int main() {
    // Forking to create investigator and Sherlock Holmes process
    pid_t pid;
    
    pid = fork();
    if (pid == 0) {
        // Investigator process
        investigatorProcess();
    } else {
        // Sherlock Holmes process
        sleep(1); // Ensure that the FIFO is created first
        sherlockHolmesProcess();
        wait(NULL); // Wait for investigator process to finish
    }

    // Cleanup the FIFOs
    unlink(FIFO1);
    unlink(FIFO2);

    return 0;
}