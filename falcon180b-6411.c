//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define TRUE    1
#define FALSE   0
#define BUFFER_SIZE 1024

// Structure for message passing
typedef struct {
    int type;
    char message[BUFFER_SIZE];
} Message;

// Function prototypes
void* consumer(void* arg);
void* producer(void* arg);

int main(int argc, char* argv[]) {
    pthread_t consumer_thread, producer_thread;
    int pipefd[2];

    // Create pipe
    if (pipe(pipefd) == -1) {
        fprintf(stderr, "Pipe failed");
        exit(EXIT_FAILURE);
    }

    printf("Pipe created with file descriptors: %d and %d\n", pipefd[0], pipefd[1]);

    // Create consumer thread
    pthread_create(&consumer_thread, NULL, consumer, (void*)pipefd[0]);

    // Create producer thread
    pthread_create(&producer_thread, NULL, producer, (void*)pipefd[1]);

    // Join threads
    pthread_join(consumer_thread, NULL);
    pthread_join(producer_thread, NULL);

    return 0;
}

// Consumer thread function
void* consumer(void* arg) {
    int fd = *(int*)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while (TRUE) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_read = read(fd, buffer, BUFFER_SIZE);

        if (bytes_read <= 0) {
            printf("Consumer: No data available\n");
            continue;
        }

        printf("Consumer: Received message: %s\n", buffer);
    }

    return NULL;
}

// Producer thread function
void* producer(void* arg) {
    int fd = *(int*)arg;
    Message message;

    while (TRUE) {
        memset(&message, 0, sizeof(Message));

        printf("Enter message type (1=string, 2=integer): ");
        scanf("%d", &message.type);

        switch (message.type) {
            case 1:
                printf("Enter string message: ");
                scanf("%[^\n]", message.message);
                break;
            case 2:
                printf("Enter integer message: ");
                scanf("%d", &message.message[0]);
                break;
            default:
                printf("Invalid message type\n");
                continue;
        }

        write(fd, &message, sizeof(Message));
    }

    return NULL;
}