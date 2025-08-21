//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2
#define PRODUCE_COUNT 10

typedef struct {
    int buffer[BUFFER_SIZE];
    int in;
    int out;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} shared_buffer;

shared_buffer sb;

void initialize_buffer(shared_buffer *sb) {
    sb->in = 0;
    sb->out = 0;
    pthread_mutex_init(&sb->mutex, NULL);
    pthread_cond_init(&sb->not_empty, NULL);
    pthread_cond_init(&sb->not_full, NULL);
}

void destroy_buffer(shared_buffer *sb) {
    pthread_mutex_destroy(&sb->mutex);
    pthread_cond_destroy(&sb->not_empty);
    pthread_cond_destroy(&sb->not_full);
}

void produce(shared_buffer *sb, int item) {
    pthread_mutex_lock(&sb->mutex);
    while ((sb->in + 1) % BUFFER_SIZE == sb->out) {
        pthread_cond_wait(&sb->not_full, &sb->mutex);
    }
    sb->buffer[sb->in] = item;
    printf("Produced: %d\n", item);
    sb->in = (sb->in + 1) % BUFFER_SIZE;
    pthread_cond_signal(&sb->not_empty);
    pthread_mutex_unlock(&sb->mutex);
}

int consume(shared_buffer *sb) {
    int item;

    pthread_mutex_lock(&sb->mutex);
    while (sb->in == sb->out) {
        pthread_cond_wait(&sb->not_empty, &sb->mutex);
    }
    item = sb->buffer[sb->out];
    printf("Consumed: %d\n", item);
    sb->out = (sb->out + 1) % BUFFER_SIZE;
    pthread_cond_signal(&sb->not_full);
    pthread_mutex_unlock(&sb->mutex);
    return item;
}

void* producer(void *arg) {
    int id = *((int *)arg);
    for (int i = 0; i < PRODUCE_COUNT; i++) {
        int item = id * 100 + i; // Unique item
        produce(&sb, item);
        usleep(rand() % 100000); // Simulating work
    }
    return NULL;
}

void* consumer(void *arg) {
    for (int i = 0; i < PRODUCE_COUNT; i++) {
        consume(&sb);
        usleep(rand() % 150000); // Simulating work
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_PRODUCERS], consumers[NUM_CONSUMERS];
    int producer_ids[NUM_PRODUCERS];

    initialize_buffer(&sb);

    // Create producer threads
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        producer_ids[i] = i;
        if (pthread_create(&producers[i], NULL, producer, &producer_ids[i]) != 0) {
            perror("Failed to create producer thread");
            exit(EXIT_FAILURE);
        }
    }

    // Create consumer threads
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        if (pthread_create(&consumers[i], NULL, consumer, NULL) != 0) {
            perror("Failed to create consumer thread");
            exit(EXIT_FAILURE);
        }
    }

    // Wait for producers to finish
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Since consumers may still be consuming, we just wait a little
    sleep(2);

    // Clean up and exit
    destroy_buffer(&sb);
    return 0;
}