//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 10

typedef struct {
    int buffer[BUFFER_SIZE];
    int in;
    int out;
    pthread_mutex_t mutex;
    pthread_cond_t cond_producer;
    pthread_cond_t cond_consumer;
} SharedBuffer;

SharedBuffer sharedBuffer;

void initSharedBuffer(SharedBuffer *b) {
    b->in = 0;
    b->out = 0;
    pthread_mutex_init(&b->mutex, NULL);
    pthread_cond_init(&b->cond_producer, NULL);
    pthread_cond_init(&b->cond_consumer, NULL);
}

void *producer(void *param) {
    int item;
    while (1) {
        item = rand() % 100; // Produce a random item
        
        pthread_mutex_lock(&sharedBuffer.mutex);
        
        while ((sharedBuffer.in + 1) % BUFFER_SIZE == sharedBuffer.out) {
            pthread_cond_wait(&sharedBuffer.cond_producer, &sharedBuffer.mutex); // wait if buffer is full
        }

        sharedBuffer.buffer[sharedBuffer.in] = item;
        printf("Producer produced: %d\n", item);
        sharedBuffer.in = (sharedBuffer.in + 1) % BUFFER_SIZE;

        pthread_cond_signal(&sharedBuffer.cond_consumer); // Signal consumers
        pthread_mutex_unlock(&sharedBuffer.mutex);
        
        sleep(rand() % 3); // Simulate production time
    }
    return NULL;
}

void *consumer(void *param) {
    int item;
    while (1) {
        pthread_mutex_lock(&sharedBuffer.mutex);

        while (sharedBuffer.in == sharedBuffer.out) {
            pthread_cond_wait(&sharedBuffer.cond_consumer, &sharedBuffer.mutex); // wait if buffer is empty
        }

        item = sharedBuffer.buffer[sharedBuffer.out];
        printf("Consumer consumed: %d\n", item);
        sharedBuffer.out = (sharedBuffer.out + 1) % BUFFER_SIZE;

        pthread_cond_signal(&sharedBuffer.cond_producer); // Signal producers
        pthread_mutex_unlock(&sharedBuffer.mutex);
        
        sleep(rand() % 5); // Simulate consumption time
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_THREADS];
    pthread_t consumers[NUM_THREADS];

    // Initialize shared buffer
    initSharedBuffer(&sharedBuffer);
    
    srand(time(NULL));

    // Create producer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&producers[i], NULL, producer, NULL) != 0) {
            perror("Failed to create producer thread");
            return 1;
        }
    }

    // Create consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&consumers[i], NULL, consumer, NULL) != 0) {
            perror("Failed to create consumer thread");
            return 1;
        }
    }

    // Join producer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Join consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&sharedBuffer.mutex);
    pthread_cond_destroy(&sharedBuffer.cond_producer);
    pthread_cond_destroy(&sharedBuffer.cond_consumer);

    return 0;
}