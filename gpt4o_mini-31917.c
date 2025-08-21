//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 10
#define NUM_ITEMS 20

typedef struct {
    int buffer[BUFFER_SIZE];
    int count;
    int in;
    int out;
    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} SharedBuffer;

SharedBuffer shared_buffer;

void init_shared_buffer() {
    shared_buffer.count = 0;
    shared_buffer.in = 0;
    shared_buffer.out = 0;
    pthread_mutex_init(&shared_buffer.mutex, NULL);
    pthread_cond_init(&shared_buffer.not_full, NULL);
    pthread_cond_init(&shared_buffer.not_empty, NULL);
}

void* producer(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        pthread_mutex_lock(&shared_buffer.mutex);

        while (shared_buffer.count == BUFFER_SIZE) {
            pthread_cond_wait(&shared_buffer.not_full, &shared_buffer.mutex);
        }

        shared_buffer.buffer[shared_buffer.in] = i;
        printf("Produced: %d\n", i);
        shared_buffer.in = (shared_buffer.in + 1) % BUFFER_SIZE;
        shared_buffer.count++;

        pthread_cond_signal(&shared_buffer.not_empty);
        pthread_mutex_unlock(&shared_buffer.mutex);
        sleep(rand() % 2); // Simulate variable production time
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        pthread_mutex_lock(&shared_buffer.mutex);

        while (shared_buffer.count == 0) {
            pthread_cond_wait(&shared_buffer.not_empty, &shared_buffer.mutex);
        }

        int item = shared_buffer.buffer[shared_buffer.out];
        printf("Consumed: %d\n", item);
        shared_buffer.out = (shared_buffer.out + 1) % BUFFER_SIZE;
        shared_buffer.count--;

        pthread_cond_signal(&shared_buffer.not_full);
        pthread_mutex_unlock(&shared_buffer.mutex);
        sleep(rand() % 2); // Simulate variable consumption time
    }
    return NULL;
}

int main(void) {
    srand(time(NULL));
    init_shared_buffer();

    pthread_t prod_thread, cons_thread;

    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Clean up
    pthread_mutex_destroy(&shared_buffer.mutex);
    pthread_cond_destroy(&shared_buffer.not_full);
    pthread_cond_destroy(&shared_buffer.not_empty);

    return 0;
}