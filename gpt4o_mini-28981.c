//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2
#define NUM_ITEMS 10

typedef struct {
    int buffer[BUFFER_SIZE];
    int count;
    int in;
    int out;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} SharedBuffer;

SharedBuffer sharedBuffer;

void init_shared_buffer(SharedBuffer* sb) {
    sb->count = 0;
    sb->in = 0;
    sb->out = 0;
    pthread_mutex_init(&sb->mutex, NULL);
    pthread_cond_init(&sb->not_empty, NULL);
    pthread_cond_init(&sb->not_full, NULL);
}

void destroy_shared_buffer(SharedBuffer* sb) {
    pthread_mutex_destroy(&sb->mutex);
    pthread_cond_destroy(&sb->not_empty);
    pthread_cond_destroy(&sb->not_full);
}

void produce(SharedBuffer* sb, int item) {
    pthread_mutex_lock(&sb->mutex);
    
    while (sb->count == BUFFER_SIZE) {
        pthread_cond_wait(&sb->not_full, &sb->mutex);
    }

    sb->buffer[sb->in] = item;
    sb->in = (sb->in + 1) % BUFFER_SIZE;
    sb->count++;
    
    printf("Produced: %d\n", item);
    
    pthread_cond_signal(&sb->not_empty);
    pthread_mutex_unlock(&sb->mutex);
}

int consume(SharedBuffer* sb) {
    int item;

    pthread_mutex_lock(&sb->mutex);
    
    while (sb->count == 0) {
        pthread_cond_wait(&sb->not_empty, &sb->mutex);
    }

    item = sb->buffer[sb->out];
    sb->out = (sb->out + 1) % BUFFER_SIZE;
    sb->count--;
    
    printf("Consumed: %d\n", item);
    
    pthread_cond_signal(&sb->not_full);
    pthread_mutex_unlock(&sb->mutex);

    return item;
}

void* producer(void* arg) {
    int id = *((int*)arg);
    for (int i = 0; i < NUM_ITEMS; i++) {
        int item = id * 100 + i; // Differentiate items from different producers
        produce(&sharedBuffer, item);
        usleep(rand() % 100000); // Sleep for a random time between produces
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        consume(&sharedBuffer);
        usleep(rand() % 200000); // Sleep for a random time between consumes
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_PRODUCERS];
    pthread_t consumers[NUM_CONSUMERS];
    int producer_ids[NUM_PRODUCERS];
    int consumer_ids[NUM_CONSUMERS];

    init_shared_buffer(&sharedBuffer);

    for (int i = 0; i < NUM_PRODUCERS; i++) {
        producer_ids[i] = i;
        pthread_create(&producers[i], NULL, producer, &producer_ids[i]);
    }

    for (int i = 0; i < NUM_CONSUMERS; i++) {
        consumer_ids[i] = i;
        pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]);
    }

    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    destroy_shared_buffer(&sharedBuffer);

    return 0;
}