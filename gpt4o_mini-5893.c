//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 10

// Shared buffer structure
typedef struct {
    int buffer[BUFFER_SIZE];
    int count;
    int in;
    int out;
    pthread_mutex_t mutex;
    pthread_cond_t full;
    pthread_cond_t empty;
} shared_buffer_t;

// Function prototypes
void *producer(void *param);
void *consumer(void *param);

shared_buffer_t shared_buffer;

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize shared buffer
    shared_buffer.count = 0;
    shared_buffer.in = 0;
    shared_buffer.out = 0;
    pthread_mutex_init(&shared_buffer.mutex, NULL);
    pthread_cond_init(&shared_buffer.full, NULL);
    pthread_cond_init(&shared_buffer.empty, NULL);

    // Create producer and consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        if (i % 2 == 0) { // Even thread IDs produce
            pthread_create(&threads[i], NULL, producer, (void *)&thread_ids[i]);
        } else { // Odd thread IDs consume
            pthread_create(&threads[i], NULL, consumer, (void *)&thread_ids[i]);
        }
    }

    // Wait for threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&shared_buffer.mutex);
    pthread_cond_destroy(&shared_buffer.full);
    pthread_cond_destroy(&shared_buffer.empty);

    printf("All threads completed!\n");
    return 0;
}

void *producer(void *param) {
    int id = *((int *)param);
    for (int i = 0; i < 5; i++) {
        sleep(rand() % 3);
        pthread_mutex_lock(&shared_buffer.mutex);

        while (shared_buffer.count == BUFFER_SIZE) {
            pthread_cond_wait(&shared_buffer.empty, &shared_buffer.mutex);
        }

        // Produce an item
        shared_buffer.buffer[shared_buffer.in] = rand() % 100;
        printf("Producer %d produced: %d\n", id, shared_buffer.buffer[shared_buffer.in]);
        shared_buffer.in = (shared_buffer.in + 1) % BUFFER_SIZE;
        shared_buffer.count++;

        pthread_cond_signal(&shared_buffer.full);
        pthread_mutex_unlock(&shared_buffer.mutex);
    }
    pthread_exit(0);
}

void *consumer(void *param) {
    int id = *((int *)param);
    for (int i = 0; i < 5; i++) {
        sleep(rand() % 3);
        pthread_mutex_lock(&shared_buffer.mutex);

        while (shared_buffer.count == 0) {
            pthread_cond_wait(&shared_buffer.full, &shared_buffer.mutex);
        }

        // Consume an item
        int item = shared_buffer.buffer[shared_buffer.out];
        printf("Consumer %d consumed: %d\n", id, item);
        shared_buffer.out = (shared_buffer.out + 1) % BUFFER_SIZE;
        shared_buffer.count--;

        pthread_cond_signal(&shared_buffer.empty);
        pthread_mutex_unlock(&shared_buffer.mutex);
    }
    pthread_exit(0);
}