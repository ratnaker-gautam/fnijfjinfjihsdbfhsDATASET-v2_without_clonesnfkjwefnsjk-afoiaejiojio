//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define PRODUCER_COUNT 2
#define CONSUMER_COUNT 2
#define NUM_ITEMS 10

typedef struct {
    int buffer[BUFFER_SIZE];
    int in;
    int out;
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} shared_buffer_t;

shared_buffer_t shared_buffer;

void initialize_buffer(shared_buffer_t* sb) {
    sb->in = 0;
    sb->out = 0;
    sb->count = 0;
    pthread_mutex_init(&sb->mutex, NULL);
    pthread_cond_init(&sb->not_empty, NULL);
    pthread_cond_init(&sb->not_full, NULL);
}

void destroy_buffer(shared_buffer_t* sb) {
    pthread_mutex_destroy(&sb->mutex);
    pthread_cond_destroy(&sb->not_empty);
    pthread_cond_destroy(&sb->not_full);
}

void produce(shared_buffer_t* sb, int item) {
    pthread_mutex_lock(&sb->mutex);
    
    while (sb->count == BUFFER_SIZE) { // Buffer is full
        pthread_cond_wait(&sb->not_full, &sb->mutex);
    }
    
    sb->buffer[sb->in] = item;
    sb->in = (sb->in + 1) % BUFFER_SIZE;
    sb->count++;
    
    printf("Produced: %d\n", item);
    
    pthread_cond_signal(&sb->not_empty);
    pthread_mutex_unlock(&sb->mutex);
}

int consume(shared_buffer_t* sb) {
    pthread_mutex_lock(&sb->mutex);
    
    while (sb->count == 0) { // Buffer is empty
        pthread_cond_wait(&sb->not_empty, &sb->mutex);
    }
    
    int item = sb->buffer[sb->out];
    sb->out = (sb->out + 1) % BUFFER_SIZE;
    sb->count--;
    
    printf("Consumed: %d\n", item);
    
    pthread_cond_signal(&sb->not_full);
    pthread_mutex_unlock(&sb->mutex);
    
    return item;
}

void* producer(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        produce(&shared_buffer, i);
        usleep(rand() % 100000); // Sleep for a random time
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        consume(&shared_buffer);
        usleep(rand() % 100000); // Sleep for a random time
    }
    return NULL;
}

int main() {
    pthread_t producers[PRODUCER_COUNT];
    pthread_t consumers[CONSUMER_COUNT];
    
    initialize_buffer(&shared_buffer);
    
    for (int i = 0; i < PRODUCER_COUNT; i++) {
        pthread_create(&producers[i], NULL, producer, NULL);
    }
    
    for (int i = 0; i < CONSUMER_COUNT; i++) {
        pthread_create(&consumers[i], NULL, consumer, NULL);
    }
    
    for (int i = 0; i < PRODUCER_COUNT; i++) {
        pthread_join(producers[i], NULL);
    }
    
    for (int i = 0; i < CONSUMER_COUNT; i++) {
        pthread_join(consumers[i], NULL);
    }
    
    destroy_buffer(&shared_buffer);
    return 0;
}