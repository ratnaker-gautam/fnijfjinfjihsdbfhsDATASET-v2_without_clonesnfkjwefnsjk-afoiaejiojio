//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 10
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2
#define NUM_ITEMS 20

typedef struct {
    int buffer[BUFFER_SIZE];
    int in;
    int out;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} circular_buffer_t;

circular_buffer_t cb;

void cb_init(circular_buffer_t *cb) {
    cb->in = 0;
    cb->out = 0;
    pthread_mutex_init(&cb->mutex, NULL);
    pthread_cond_init(&cb->not_empty, NULL);
    pthread_cond_init(&cb->not_full, NULL);
}

void cb_destroy(circular_buffer_t *cb) {
    pthread_mutex_destroy(&cb->mutex);
    pthread_cond_destroy(&cb->not_empty);
    pthread_cond_destroy(&cb->not_full);
}

void cb_put(circular_buffer_t *cb, int item) {
    pthread_mutex_lock(&cb->mutex);
    while ((cb->in + 1) % BUFFER_SIZE == cb->out) {
        pthread_cond_wait(&cb->not_full, &cb->mutex);
    }

    cb->buffer[cb->in] = item;
    cb->in = (cb->in + 1) % BUFFER_SIZE;

    pthread_cond_signal(&cb->not_empty);
    pthread_mutex_unlock(&cb->mutex);
}

int cb_get(circular_buffer_t *cb) {
    int item;

    pthread_mutex_lock(&cb->mutex);
    while (cb->in == cb->out) {
        pthread_cond_wait(&cb->not_empty, &cb->mutex);
    }

    item = cb->buffer[cb->out];
    cb->out = (cb->out + 1) % BUFFER_SIZE;

    pthread_cond_signal(&cb->not_full);
    pthread_mutex_unlock(&cb->mutex);

    return item;
}

void *producer(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < NUM_ITEMS; i++) {
        int item = id * 100 + i; // Unique item number for each producer
        printf("Producer %d produced: %d\n", id, item);
        cb_put(&cb, item);
        usleep((rand() % 100) * 1000); // Sleep for a random time
    }
    return NULL;
}

void *consumer(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < NUM_ITEMS; i++) {
        int item = cb_get(&cb);
        printf("Consumer %d consumed: %d\n", id, item);
        usleep((rand() % 150) * 1000); // Sleep for a random time
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_PRODUCERS];
    pthread_t consumers[NUM_CONSUMERS];
    int producer_ids[NUM_PRODUCERS];
    int consumer_ids[NUM_CONSUMERS];

    cb_init(&cb);

    for (int i = 0; i < NUM_PRODUCERS; i++) {
        producer_ids[i] = i;
        pthread_create(&producers[i], NULL, producer, (void *)&producer_ids[i]);
    }

    for (int i = 0; i < NUM_CONSUMERS; i++) {
        consumer_ids[i] = i;
        pthread_create(&consumers[i], NULL, consumer, (void *)&consumer_ids[i]);
    }

    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    cb_destroy(&cb);
    return 0;
}