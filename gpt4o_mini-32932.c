//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>

#define FIFO_NAME "my_fifo"
#define BUFFER_SIZE 100

void producer() {
    int fd;
    char buffer[BUFFER_SIZE];

    // Create FIFO (named pipe)
    mkfifo(FIFO_NAME, 0666);

    // Seed the random number generator
    srand(time(NULL));

    while (1) {
        // Generate a random number
        int num = rand() % 100;

        // Write to FIFO
        fd = open(FIFO_NAME, O_WRONLY);
        snprintf(buffer, BUFFER_SIZE, "%d", num);
        write(fd, buffer, strlen(buffer) + 1);
        printf("Produced: %d\n", num);
        close(fd);

        // Sleep for a while to simulate work
        sleep(1);
    }
}

void consumer() {
    int fd;
    char buffer[BUFFER_SIZE];

    while (1) {
        // Read from FIFO
        fd = open(FIFO_NAME, O_RDONLY);
        read(fd, buffer, BUFFER_SIZE);
        int num = atoi(buffer);
        printf("Consumed: %d\n", num);
        close(fd);

        // Simulate processing of the number
        sleep(2);
    }
}

int main() {
    pid_t pid;

    // Forking the process to create producer and consumer
    pid = fork();

    if (pid == 0) {
        // Child process - Producer
        producer();
    } else if (pid > 0) {
        // Parent process - Consumer
        consumer();
    } else {
        // Fork failed
        perror("Fork failed");
        return 1;
    }

    return 0;
}