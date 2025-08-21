//GPT-4o-mini DATASET v1.0 Category: Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_MSG_LENGTH 256
#define BUFFER_SIZE 10

char messageBuffer[BUFFER_SIZE][MAX_MSG_LENGTH]; // circular buffer for messages
int messageCount = 0;
int readIndex = 0;
int writeIndex = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condVar = PTHREAD_COND_INITIALIZER;

void* messageInput(void* arg) {
    char input[MAX_MSG_LENGTH];
    while (1) {
        printf("You: ");
        fgets(input, MAX_MSG_LENGTH, stdin);
        
        // Remove newline character from input if present
        input[strcspn(input, "\n")] = 0;

        pthread_mutex_lock(&mutex);
        if (messageCount < BUFFER_SIZE) {
            strcpy(messageBuffer[writeIndex], input);
            writeIndex = (writeIndex + 1) % BUFFER_SIZE;
            messageCount++;
            pthread_cond_signal(&condVar);
        } else {
            printf("Message buffer full! Discarding message.\n");
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* messageOutput(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        while (messageCount == 0) {
            pthread_cond_wait(&condVar, &mutex);
        }
        
        printf("Friend: %s\n", messageBuffer[readIndex]);
        readIndex = (readIndex + 1) % BUFFER_SIZE;
        messageCount--;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t inputThread, outputThread;

    // Create threads for input and output
    if (pthread_create(&inputThread, NULL, messageInput, NULL) != 0) {
        perror("Failed to create input thread");
        return 1;
    }
    if (pthread_create(&outputThread, NULL, messageOutput, NULL) != 0) {
        perror("Failed to create output thread");
        return 1;
    }

    // Wait for threads to finish (they won't, but this ensures cleanup)
    pthread_join(inputThread, NULL);
    pthread_join(outputThread, NULL);

    return 0;
}