//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_BUFFER_SIZE 5

typedef struct {
    int buffer[MAX_BUFFER_SIZE];
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} CircularBuffer;

CircularBuffer cb;

void initialize_buffer(CircularBuffer *cb) {
    cb->count = 0;
    pthread_mutex_init(&cb->mutex, NULL);
    pthread_cond_init(&cb->not_empty, NULL);
    pthread_cond_init(&cb->not_full, NULL);
}

void destroy_buffer(CircularBuffer *cb) {
    pthread_mutex_destroy(&cb->mutex);
    pthread_cond_destroy(&cb->not_empty);
    pthread_cond_destroy(&cb->not_full);
}

void produce(int item) {
    pthread_mutex_lock(&cb.mutex);
    while (cb.count == MAX_BUFFER_SIZE) {
        pthread_cond_wait(&cb.not_full, &cb.mutex);
    }

    cb.buffer[cb.count++] = item;
    printf("Produced: %d\n", item);
    pthread_cond_signal(&cb.not_empty);
    pthread_mutex_unlock(&cb.mutex);
}

int consume() {
    pthread_mutex_lock(&cb.mutex);
    while (cb.count == 0) {
        pthread_cond_wait(&cb.not_empty, &cb.mutex);
    }

    int item = cb.buffer[--cb.count];
    printf("Consumed: %d\n", item);
    pthread_cond_signal(&cb.not_full);
    pthread_mutex_unlock(&cb.mutex);
    return item;
}

void *producer(void *arg) {
    for (int i = 0; i < 10; i++) {
        usleep(rand() % 100000); // Simulate some work
        produce(i);
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 0; i < 10; i++) {
        usleep(rand() % 150000); // Simulate some work
        consume();
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for randomness
    initialize_buffer(&cb);
    
    pthread_t prod_thread, cons_thread;

    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    destroy_buffer(&cb);
    return 0;
}