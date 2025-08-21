//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 10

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

void initBuffer(SharedBuffer *sb) {
    sb->count = 0;
    sb->in = 0;
    sb->out = 0;
    pthread_mutex_init(&(sb->mutex), NULL);
    pthread_cond_init(&(sb->not_empty), NULL);
    pthread_cond_init(&(sb->not_full), NULL);
}

void destroyBuffer(SharedBuffer *sb) {
    pthread_mutex_destroy(&(sb->mutex));
    pthread_cond_destroy(&(sb->not_empty));
    pthread_cond_destroy(&(sb->not_full));
}

void produce(SharedBuffer *sb, int data) {
    pthread_mutex_lock(&(sb->mutex));
    
    while (sb->count == BUFFER_SIZE) {
        pthread_cond_wait(&(sb->not_full), &(sb->mutex));
    }
    
    sb->buffer[sb->in] = data;
    sb->in = (sb->in + 1) % BUFFER_SIZE;
    sb->count++;
    
    pthread_cond_signal(&(sb->not_empty));
    pthread_mutex_unlock(&(sb->mutex));
}

int consume(SharedBuffer *sb) {
    pthread_mutex_lock(&(sb->mutex));
    
    while (sb->count == 0) {
        pthread_cond_wait(&(sb->not_empty), &(sb->mutex));
    }
    
    int data = sb->buffer[sb->out];
    sb->out = (sb->out + 1) % BUFFER_SIZE;
    sb->count--;
    
    pthread_cond_signal(&(sb->not_full));
    pthread_mutex_unlock(&(sb->mutex));
    
    return data;
}

void* producer(void* arg) {
    int id = *((int*)arg);
    for (int i = 0; i < 20; i++) {
        int data = id * 100 + i;
        printf("Producer %d producing %d\n", id, data);
        produce(&sharedBuffer, data);
        usleep(rand() % 100000);
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < 20; i++) {
        int data = consume(&sharedBuffer);
        printf("Consumer consumed %d\n", data);
        usleep(rand() % 150000);
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_THREADS];
    pthread_t consumers[NUM_THREADS];
    int ids[NUM_THREADS];

    initBuffer(&sharedBuffer);

    // Create producer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&producers[i], NULL, producer, &ids[i]);
    }

    // Create consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&consumers[i], NULL, consumer, NULL);
    }

    // Wait for producer threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Since consumers run a fixed amount of time, we just join them once.
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }

    destroyBuffer(&sharedBuffer);
    return 0;
}