//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 10

typedef struct {
    int buffer[BUFFER_SIZE];
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} CircularBuffer;

CircularBuffer circularBuffer;

void initBuffer(CircularBuffer *cb) {
    cb->count = 0;
    pthread_mutex_init(&cb->mutex, NULL);
    pthread_cond_init(&cb->not_empty, NULL);
    pthread_cond_init(&cb->not_full, NULL);
}

void destroyBuffer(CircularBuffer *cb) {
    pthread_mutex_destroy(&cb->mutex);
    pthread_cond_destroy(&cb->not_empty);
    pthread_cond_destroy(&cb->not_full);
}

void produce(CircularBuffer *cb, int item) {
    pthread_mutex_lock(&cb->mutex);
    while (cb->count == BUFFER_SIZE) {
        pthread_cond_wait(&cb->not_full, &cb->mutex);
    }

    cb->buffer[cb->count] = item;
    cb->count++;
    printf("Produced: %d\n", item);
    
    pthread_cond_signal(&cb->not_empty);
    pthread_mutex_unlock(&cb->mutex);
}

int consume(CircularBuffer *cb) {
    int item;

    pthread_mutex_lock(&cb->mutex);
    while (cb->count == 0) {
        pthread_cond_wait(&cb->not_empty, &cb->mutex);
    }

    item = cb->buffer[cb->count - 1];
    cb->count--;
    printf("Consumed: %d\n", item);
    
    pthread_cond_signal(&cb->not_full);
    pthread_mutex_unlock(&cb->mutex);
    
    return item;
}

void *producer(void *arg) {
    int item;
    for (item = 1; item <= 20; item++) {
        produce(&circularBuffer, item);
        usleep(100000);  // Simulate production time
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 0; i < 20; i++) {
        consume(&circularBuffer);
        usleep(200000);  // Simulate consumption time
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    
    initBuffer(&circularBuffer);
    
    // Create producer thread
    pthread_create(&threads[0], NULL, producer, NULL);
    
    // Create consumer threads
    for (int i = 1; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, consumer, NULL);
    }
    
    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    destroyBuffer(&circularBuffer);
    
    return 0;
}