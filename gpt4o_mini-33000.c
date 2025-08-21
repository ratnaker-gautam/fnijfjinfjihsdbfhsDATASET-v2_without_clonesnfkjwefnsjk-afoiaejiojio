//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_MESSAGES 100
#define SPAM_THRESHOLD 5

// Structure to hold message data and its count
typedef struct {
    char message[256];
    int count;
} MessageRecord;

// Global array to store messages and their counts
MessageRecord messages[MAX_MESSAGES];
int message_count = 0;
pthread_mutex_t mutex;

void* analyze_messages(void* arg) {
    while (1) {
        sleep(1); // Simulate periodic analysis
        pthread_mutex_lock(&mutex);
        
        for (int i = 0; i < message_count; i++) {
            if (messages[i].count > SPAM_THRESHOLD) {
                printf("Spam detected! Message: \"%s\" (Count: %d)\n", messages[i].message, messages[i].count);
            }
        }
        
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* receive_messages(void* arg) {
    char input[256];
    
    while (1) {
        printf("Enter message: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove trailing newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        pthread_mutex_lock(&mutex);
        
        // Check if the message already exists
        int found = 0;
        for (int i = 0; i < message_count; i++) {
            if (strcmp(messages[i].message, input) == 0) {
                messages[i].count++;
                found = 1;
                break;
            }
        }

        // If it's a new message, add it to the records
        if (!found && message_count < MAX_MESSAGES) {
            strcpy(messages[message_count].message, input);
            messages[message_count].count = 1;
            message_count++;
        }
        
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_mutex_init(&mutex, NULL);
    
    pthread_t analyzer_thread, receiver_thread;
    
    // Create threads for receiving messages and analyzing messages
    pthread_create(&receiver_thread, NULL, receive_messages, NULL);
    pthread_create(&analyzer_thread, NULL, analyze_messages, NULL);
    
    // Wait for threads to finish (they will run indefinitely)
    pthread_join(receiver_thread, NULL);
    pthread_join(analyzer_thread, NULL);
    
    pthread_mutex_destroy(&mutex);
    
    return 0;
}