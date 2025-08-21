//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_MESSAGE_LENGTH 256
#define MAX_MESSAGES 100
#define NUM_THREADS 4

typedef struct {
    char messages[MAX_MESSAGES][MAX_MESSAGE_LENGTH];
    int count;
    pthread_mutex_t lock;
} SharedData;

SharedData sharedData;

void* spamDetector(void* arg) {
    char* keywords[] = {"spam", "cheap", "win", "free", "click here"};
    int numKeywords = sizeof(keywords) / sizeof(keywords[0]);

    while (1) {
        pthread_mutex_lock(&sharedData.lock);
        for (int i = 0; i < sharedData.count; i++) {
            for (int j = 0; j < numKeywords; j++) {
                if (strstr(sharedData.messages[i], keywords[j]) != NULL) {
                    printf("Spam detected in message #%d: %s\n", i, sharedData.messages[i]);
                    break; // Exit after detecting one keyword
                }
            }
        }
        pthread_mutex_unlock(&sharedData.lock);
        sleep(1); // Prevent busy waiting
    }
    return NULL;
}

void* messageReader(void* arg) {
    char input[MAX_MESSAGE_LENGTH];
    while (1) {
        printf("Enter a message (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            exit(0);
        }

        pthread_mutex_lock(&sharedData.lock);
        if (sharedData.count < MAX_MESSAGES) {
            strcpy(sharedData.messages[sharedData.count++], input);
        } else {
            printf("Message storage full!\n");
        }
        pthread_mutex_unlock(&sharedData.lock);
    }
    return NULL;
}

int main() {
    sharedData.count = 0;
    pthread_mutex_init(&sharedData.lock, NULL);

    pthread_t readerThread;
    pthread_t detectorThreads[NUM_THREADS];

    // Create the message reader thread
    pthread_create(&readerThread, NULL, messageReader, NULL);

    // Create the spam detector threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&detectorThreads[i], NULL, spamDetector, NULL);
    }

    // Wait for the reader thread to finish
    pthread_join(readerThread, NULL);

    // Just for cleanup (though we won't reach it)
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cancel(detectorThreads[i]); // Cancel the detector threads
        pthread_join(detectorThreads[i], NULL);
    }

    pthread_mutex_destroy(&sharedData.lock);
    return 0;
}