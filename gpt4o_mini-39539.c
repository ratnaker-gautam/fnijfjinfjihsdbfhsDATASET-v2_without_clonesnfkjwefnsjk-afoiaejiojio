//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 10
#define NUM_ITEMS 100

typedef struct {
    int buffer[BUFFER_SIZE];
    int count;
    int in;
    int out;
    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} CircularBuffer;

CircularBuffer cb;

void initialize_buffer() {
    cb.count = 0;
    cb.in = 0;
    cb.out = 0;
    pthread_mutex_init(&cb.mutex, NULL);
    pthread_cond_init(&cb.not_full, NULL);
    pthread_cond_init(&cb.not_empty, NULL);
}

void destroy_buffer() {
    pthread_mutex_destroy(&cb.mutex);
    pthread_cond_destroy(&cb.not_full);
    pthread_cond_destroy(&cb.not_empty);
}

void produce(int item) {
    pthread_mutex_lock(&cb.mutex);
    while (cb.count == BUFFER_SIZE) {
        pthread_cond_wait(&cb.not_full, &cb.mutex);
    }
    cb.buffer[cb.in] = item;
    cb.in = (cb.in + 1) % BUFFER_SIZE;
    cb.count++;
    printf("Produced: %d\n", item);
    pthread_cond_signal(&cb.not_empty);
    pthread_mutex_unlock(&cb.mutex);
}

int consume() {
    int item;
    pthread_mutex_lock(&cb.mutex);
    while (cb.count == 0) {
        pthread_cond_wait(&cb.not_empty, &cb.mutex);
    }
    item = cb.buffer[cb.out];
    cb.out = (cb.out + 1) % BUFFER_SIZE;
    cb.count--;
    printf("Consumed: %d\n", item);
    pthread_cond_signal(&cb.not_full);
    pthread_mutex_unlock(&cb.mutex);
    return item;
}

void* producer_thread(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        produce(i);
        usleep(rand() % 100000); // Sleep for a random time
    }
    return NULL;
}

void* consumer_thread(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        consume();
        usleep(rand() % 100000); // Sleep for a random time
    }
    return NULL;
}

int main() {
    pthread_t producer, consumer;

    initialize_buffer();

    pthread_create(&producer, NULL, producer_thread, NULL);
    pthread_create(&consumer, NULL, consumer_thread, NULL);

    pthread_join(producer, NULL);
    pthread_join(consumer, NULL);

    destroy_buffer();
    return 0;
}