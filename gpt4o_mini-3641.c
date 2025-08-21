//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define QUEUE_SIZE 10
#define NUM_PRODUCERS 3
#define NUM_CONSUMERS 3

typedef struct {
    int items[QUEUE_SIZE];
    int front;
    int rear;
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} Queue;

Queue queue;

void initQueue(Queue* q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
    pthread_mutex_init(&(q->mutex), NULL);
    pthread_cond_init(&(q->not_empty), NULL);
    pthread_cond_init(&(q->not_full), NULL);
}

void enqueue(Queue* q, int item) {
    pthread_mutex_lock(&(q->mutex));
    while (q->count == QUEUE_SIZE) {
        pthread_cond_wait(&(q->not_full), &(q->mutex));
    }

    q->items[q->rear] = item;
    q->rear = (q->rear + 1) % QUEUE_SIZE;
    q->count++;
    printf("Produced: %d\n", item);

    pthread_cond_signal(&(q->not_empty));
    pthread_mutex_unlock(&(q->mutex));
}

int dequeue(Queue* q) {
    pthread_mutex_lock(&(q->mutex));
    while (q->count == 0) {
        pthread_cond_wait(&(q->not_empty), &(q->mutex));
    }

    int item = q->items[q->front];
    q->front = (q->front + 1) % QUEUE_SIZE;
    q->count--;
    printf("Consumed: %d\n", item);

    pthread_cond_signal(&(q->not_full));
    pthread_mutex_unlock(&(q->mutex));
    return item;
}

void* producer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < 5; i++) {
        int item = id * 10 + i; // Sample item creation based on producer ID
        enqueue(&queue, item);
        sleep(rand() % 3); // Random sleep to simulate varying production times
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < 5; i++) {
        dequeue(&queue);
        sleep(rand() % 2); // Random sleep to simulate varying consumption times
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_PRODUCERS], consumers[NUM_CONSUMERS];
    int ids[NUM_PRODUCERS];

    initQueue(&queue);

    // Create producer threads
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        ids[i] = i;
        pthread_create(&producers[i], NULL, producer, &ids[i]);
    }

    // Create consumer threads
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_create(&consumers[i], NULL, consumer, NULL);
    }

    // Wait for producers to finish
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Wait for consumers to finish
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&(queue.mutex));
    pthread_cond_destroy(&(queue.not_empty));
    pthread_cond_destroy(&(queue.not_full));

    return 0;
}