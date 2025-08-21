//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define NUM_THREADS 4
#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256

// Define a structure to hold message data
typedef struct {
    char messages[MAX_MESSAGES][MESSAGE_LENGTH];
    int num_messages;
} MessageQueue;

// Structure to hold arguments for each thread
typedef struct {
    MessageQueue *queue;
    int thread_id;
} ThreadData;

// List of spam keywords
const char *spam_keywords[] = {"money", "win", "prize", "free", "click here"};

int is_spam(const char *message) {
    for (int i = 0; i < sizeof(spam_keywords) / sizeof(spam_keywords[0]); i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1; // Message is spam
        }
    }
    return 0; // Message is not spam
}

void *process_messages(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    MessageQueue *queue = data->queue;
    int thread_id = data->thread_id;

    printf("Thread %d started processing messages.\n", thread_id);
    
    for (int i = 0; i < queue->num_messages; i++) {
        if (is_spam(queue->messages[i])) {
            printf("Thread %d: Spam detected: %s\n", thread_id, queue->messages[i]);
        } else {
            printf("Thread %d: Not spam: %s\n", thread_id, queue->messages[i]);
        }
    }

    pthread_exit(NULL);
}

int main() {
    MessageQueue queue;
    int num_messages, num_threads, rc;
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    // Initialize the message queue
    printf("Enter the number of messages (max %d): ", MAX_MESSAGES);
    scanf("%d", &num_messages);
    
    if (num_messages > MAX_MESSAGES) {
        printf("Too many messages! Maximum allowed is %d.\n", MAX_MESSAGES);
        return 1;
    }
    
    getchar(); // Consume newline character after scanning number
    printf("Enter the messages:\n");
    
    for (int i = 0; i < num_messages; i++) {
        printf("Message %d: ", i + 1);
        fgets(queue.messages[i], MESSAGE_LENGTH, stdin);
        strtok(queue.messages[i], "\n"); // Remove newline character
    }
    queue.num_messages = num_messages;

    // Create threads to process messages
    for (num_threads = 0; num_threads < NUM_THREADS; num_threads++) {
        thread_data[num_threads].queue = &queue;
        thread_data[num_threads].thread_id = num_threads;
        rc = pthread_create(&threads[num_threads], NULL, process_messages, &thread_data[num_threads]);
        
        if (rc) {
            printf("Error creating thread %d: %d\n", num_threads, rc);
            exit(-1);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All messages processed. Exiting...\n");
    pthread_exit(NULL);
}