//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 10

// Shared data structure
typedef struct {
    int buffer[BUFFER_SIZE];
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} SharedBuffer;

SharedBuffer shared_buffer;

// Producer thread function
void *producer(void *arg) {
    int thread_id = *(int *)arg;
    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&shared_buffer.mutex);
        
        // Wait if buffer is full
        while (shared_buffer.count == BUFFER_SIZE) {
            pthread_cond_wait(&shared_buffer.not_full, &shared_buffer.mutex);
        }
        
        // Produce an item
        int item = rand() % 100;
        shared_buffer.buffer[shared_buffer.count] = item;
        printf("Producer %d produced: %d\n", thread_id, item);
        shared_buffer.count++;
        
        // Signal that buffer is not empty
        pthread_cond_signal(&shared_buffer.not_empty);
        pthread_mutex_unlock(&shared_buffer.mutex);
        
        sleep(rand() % 2); // Random sleep to simulate time taken for production
    }
    pthread_exit(NULL);
}

// Consumer thread function
void *consumer(void *arg) {
    int thread_id = *(int *)arg;
    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&shared_buffer.mutex);
        
        // Wait if buffer is empty
        while (shared_buffer.count == 0) {
            pthread_cond_wait(&shared_buffer.not_empty, &shared_buffer.mutex);
        }
        
        // Consume an item
        int item = shared_buffer.buffer[shared_buffer.count - 1];
        shared_buffer.count--;
        printf("Consumer %d consumed: %d\n", thread_id, item);
        
        // Signal that buffer is not full
        pthread_cond_signal(&shared_buffer.not_full);
        pthread_mutex_unlock(&shared_buffer.mutex);
        
        sleep(rand() % 2); // Random sleep to simulate time taken for consumption
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t producers[NUM_THREADS];
    pthread_t consumers[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize shared buffer
    shared_buffer.count = 0;
    pthread_mutex_init(&shared_buffer.mutex, NULL);
    pthread_cond_init(&shared_buffer.not_empty, NULL);
    pthread_cond_init(&shared_buffer.not_full, NULL);

    // Create producer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1; // Thread IDs starting from 1
        if (pthread_create(&producers[i], NULL, producer, (void *)&thread_ids[i]) != 0) {
            perror("Failed to create producer thread");
            return 1;
        }
    }

    // Create consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1; // Thread IDs starting from 1
        if (pthread_create(&consumers[i], NULL, consumer, (void *)&thread_ids[i]) != 0) {
            perror("Failed to create consumer thread");
            return 1;
        }
    }

    // Wait for producer threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Wait for consumer threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&shared_buffer.mutex);
    pthread_cond_destroy(&shared_buffer.not_empty);
    pthread_cond_destroy(&shared_buffer.not_full);

    printf("All threads finished execution. Exiting program.\n");
    return 0;
}