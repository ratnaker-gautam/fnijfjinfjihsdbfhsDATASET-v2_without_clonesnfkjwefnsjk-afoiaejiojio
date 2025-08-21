//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_MESSAGE_LEN 1024

void producer(int fd[2]) {
    char message[MAX_MESSAGE_LEN];
    while (1) {
        // Generate a random message
        snprintf(message, sizeof(message), "Message %d", rand() % 100);

        // Write the message to the pipe
        write(fd[1], message, strlen(message));

        // Sleep for a random amount of time
        usleep(rand() % 1000);
    }
}

void consumer(int fd[2]) {
    char message[MAX_MESSAGE_LEN];
    while (1) {
        // Read a message from the pipe
        read(fd[0], message, sizeof(message));

        // Print the message to the console
        printf("Received message: %s\n", message);

        // Sleep for a random amount of time
        usleep(rand() % 1000);
    }
}

int main() {
    int p[2];
    pipe(p);

    // Fork the producer and consumer processes
    pid_t pid = fork();
    if (pid == 0) {
        producer(p);
    } else {
        consumer(p);
    }

    return 0;
}