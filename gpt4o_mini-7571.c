//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define FIFO_NAME "my_fifo"
#define BUFFER_SIZE 20

void create_fifo() {
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }
}

void producer() {
    int fd;
    int number;

    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("open for writing");
        exit(EXIT_FAILURE);
    }

    srand(time(NULL)); // Seed for random number generation

    for (int i = 0; i < 10; i++) {
        number = rand() % 100; // Generate a random number between 0 and 99
        printf("Producer: Writing %d to FIFO\n", number);
        write(fd, &number, sizeof(number));
        sleep(1); // Simulate time taken to produce
    }

    close(fd);
}

void consumer() {
    int fd;
    int number;

    fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("open for reading");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 10; i++) {
        read(fd, &number, sizeof(number));
        printf("Consumer: Read %d from FIFO\n", number);
    }

    close(fd);
}

int main() {
    create_fifo();

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process - Consumer
        consumer();
    } else {
        // Parent process - Producer
        producer();
        wait(NULL); // Wait for the consumer to finish
    }

    // Clean up and remove the FIFO
    unlink(FIFO_NAME);
    return 0;
}