//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_THREADS 5
#define QUEUE_SIZE 10

typedef struct {
    int buffer[QUEUE_SIZE];
    int count;
    int in;
    int out;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} SharedQueue;

SharedQueue queue;

void initialize_queue(SharedQueue *q) {
    q->count = 0;
    q->in = 0;
    q->out = 0;
    pthread_mutex_init(&(q->mutex), NULL);
    pthread_cond_init(&(q->not_empty), NULL);
    pthread_cond_init(&(q->not_full), NULL);
}

void enqueue(SharedQueue *q, int item) {
    pthread_mutex_lock(&(q->mutex));
    while (q->count == QUEUE_SIZE) {
        pthread_cond_wait(&(q->not_full), &(q->mutex));
    }
    q->buffer[q->in] = item;
    q->in = (q->in + 1) % QUEUE_SIZE;
    q->count++;
    pthread_cond_signal(&(q->not_empty));
    pthread_mutex_unlock(&(q->mutex));
}

int dequeue(SharedQueue *q) {
    int item;
    pthread_mutex_lock(&(q->mutex));
    while (q->count == 0) {
        pthread_cond_wait(&(q->not_empty), &(q->mutex));
    }
    item = q->buffer[q->out];
    q->out = (q->out + 1) % QUEUE_SIZE;
    q->count--;
    pthread_cond_signal(&(q->not_full));
    pthread_mutex_unlock(&(q->mutex));
    return item;
}

void* producer(void* arg) {
    int id = *((int*)arg);
    for (int i = 0; i < 10; i++) {
        int item = id * 100 + i;
        printf("Producer %d: Producing %d\n", id, item);
        enqueue(&queue, item);
        sleep(rand() % 2);  // Sleep for 0-1 seconds
    }
    return NULL;
}

void* consumer(void* arg) {
    int id = *((int*)arg);
    for (int i = 0; i < 10; i++) {
        int item = dequeue(&queue);
        printf("Consumer %d: Consuming %d\n", id, item);
        sleep(rand() % 3);  // Sleep for 0-2 seconds
    }
    return NULL;
}

int main() {
    srand(time(0));
    pthread_t producers[NUM_THREADS];
    pthread_t consumers[NUM_THREADS];
    int ids[NUM_THREADS];

    initialize_queue(&queue);

    // Create producer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i + 1;
        pthread_create(&producers[i], NULL, producer, (void*)&ids[i]);
    }

    // Create consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer, (void*)&ids[i]);
    }

    // Join producer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Join consumer threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(consumers[i], NULL);
    }

    printf("All producers and consumers have finished processing.\n");

    pthread_mutex_destroy(&(queue.mutex));
    pthread_cond_destroy(&(queue.not_empty));
    pthread_cond_destroy(&(queue.not_full));

    return 0;
}