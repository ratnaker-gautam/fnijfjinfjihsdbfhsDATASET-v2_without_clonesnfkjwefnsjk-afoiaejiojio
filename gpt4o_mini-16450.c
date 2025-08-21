//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 5
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 3
#define NUM_ITEMS 10

typedef struct {
    int buffer[MAX_BUFFER_SIZE];
    int count;
    int in, out;
    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} BoundedBuffer;

BoundedBuffer sharedBuffer;

void initializeBuffer(BoundedBuffer *b) {
    b->count = 0;
    b->in = 0;
    b->out = 0;
    pthread_mutex_init(&b->mutex, NULL);
    pthread_cond_init(&b->not_full, NULL);
    pthread_cond_init(&b->not_empty, NULL);
}

void cleanupBuffer(BoundedBuffer *b) {
    pthread_mutex_destroy(&b->mutex);
    pthread_cond_destroy(&b->not_full);
    pthread_cond_destroy(&b->not_empty);
}

void produce(BoundedBuffer *b, int item) {
    pthread_mutex_lock(&b->mutex);
    while (b->count == MAX_BUFFER_SIZE) {
        pthread_cond_wait(&b->not_full, &b->mutex);
    }
    
    b->buffer[b->in] = item;
    b->in = (b->in + 1) % MAX_BUFFER_SIZE;
    b->count++;
    
    printf("Produced: %d (Buffer count: %d)\n", item, b->count);
    
    pthread_cond_signal(&b->not_empty);
    pthread_mutex_unlock(&b->mutex);
}

int consume(BoundedBuffer *b) {
    int item;
    
    pthread_mutex_lock(&b->mutex);
    while (b->count == 0) {
        pthread_cond_wait(&b->not_empty, &b->mutex);
    }
    
    item = b->buffer[b->out];
    b->out = (b->out + 1) % MAX_BUFFER_SIZE;
    b->count--;
    
    printf("Consumed: %d (Buffer count: %d)\n", item, b->count);
    
    pthread_cond_signal(&b->not_full);
    pthread_mutex_unlock(&b->mutex);
    
    return item;
}

void *producer(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < NUM_ITEMS; i++) {
        int item = id * 100 + i; // Unique item generation
        produce(&sharedBuffer, item);
        sleep(rand() % 2); // Simulate variable production time
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        consume(&sharedBuffer);
        sleep(rand() % 2); // Simulate variable consumption time
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t producers[NUM_PRODUCERS], consumers[NUM_CONSUMERS];
    int producer_ids[NUM_PRODUCERS], consumer_ids[NUM_CONSUMERS];

    initializeBuffer(&sharedBuffer);

    for (int i = 0; i < NUM_PRODUCERS; i++) {
        producer_ids[i] = i + 1;
        pthread_create(&producers[i], NULL, producer, &producer_ids[i]);
    }

    for (int i = 0; i < NUM_CONSUMERS; i++) {
        consumer_ids[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]);
    }

    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    cleanupBuffer(&sharedBuffer);
    
    return 0;
}