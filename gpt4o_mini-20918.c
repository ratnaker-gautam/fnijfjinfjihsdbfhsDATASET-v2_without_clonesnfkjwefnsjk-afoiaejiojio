//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_MESSAGE_LENGTH 100
#define NUM_THREADS 3

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    char encodedMessage[MAX_MESSAGE_LENGTH];
} ThreadData;

void* encodeMessage(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    for (int i = 0; data->message[i] != '\0'; i++) {
        // Simple encoding: Shift each character by 1
        data->encodedMessage[i] = data->message[i] + 1;
    }
    data->encodedMessage[strlen(data->message)] = '\0'; // Null-terminate
    printf("Encoded Message: %s\n", data->encodedMessage);
    pthread_exit(NULL);
}

void* decodeMessage(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    char decodedMessage[MAX_MESSAGE_LENGTH];
    for (int i = 0; data->encodedMessage[i] != '\0'; i++) {
        // Simple decoding: Shift back each character by 1
        decodedMessage[i] = data->encodedMessage[i] - 1;
    }
    decodedMessage[strlen(data->encodedMessage)] = '\0'; // Null-terminate
    printf("Decoded Message: %s\n", decodedMessage);
    pthread_exit(NULL);
}

void* processMessage(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    printf("Processing Message: %s\n", data->message);
    // Simulate some processing
    sleep(1);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data;
    
    // Initialize message
    strncpy(data.message, "HELLO", MAX_MESSAGE_LENGTH);
    data.encodedMessage[0] = '\0'; // Initialize encodedMessage

    // Create threads to encode, decode, and process the message
    if (pthread_create(&threads[0], NULL, encodeMessage, (void*)&data) != 0) {
        perror("Failed to create encode thread");
        exit(EXIT_FAILURE);
    }
    
    // Wait for encode thread to finish
    pthread_join(threads[0], NULL);
    
    if (pthread_create(&threads[1], NULL, decodeMessage, (void*)&data) != 0) {
        perror("Failed to create decode thread");
        exit(EXIT_FAILURE);
    }
    
    // Wait for decode thread to finish
    pthread_join(threads[1], NULL);
    
    if (pthread_create(&threads[2], NULL, processMessage, (void*)&data) != 0) {
        perror("Failed to create process thread");
        exit(EXIT_FAILURE);
    }
    
    // Wait for process thread to finish
    pthread_join(threads[2], NULL);

    printf("All threads have completed their tasks.\n");
    return 0;
}