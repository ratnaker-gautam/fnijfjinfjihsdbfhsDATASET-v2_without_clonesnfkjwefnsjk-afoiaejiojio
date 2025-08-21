//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define QUEUE_SIZE 10

typedef struct {
    int items[QUEUE_SIZE];
    int head;
    int tail;
    pthread_mutex_t lock;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} queue_t;

void queue_init(queue_t *queue) {
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->not_empty, NULL);
    pthread_cond_init(&queue->not_full, NULL);
    queue->head = 0;
    queue->tail = 0;
}

void queue_destroy(queue_t *queue) {
    pthread_mutex_destroy(&queue->lock);
    pthread_cond_destroy(&queue->not_empty);
    pthread_cond_destroy(&queue->not_full);
}

int queue_is_empty(queue_t *queue) {
    int empty;

    pthread_mutex_lock(&queue->lock);
    empty = (queue->head == queue->tail);
    pthread_mutex_unlock(&queue->lock);

    return empty;
}

int queue_is_full(queue_t *queue) {
    int full;

    pthread_mutex_lock(&queue->lock);
    full = ((queue->tail + 1) % QUEUE_SIZE == queue->head);
    pthread_mutex_unlock(&queue->lock);

    return full;
}

void queue_enqueue(queue_t *queue, int item) {
    pthread_mutex_lock(&queue->lock);

    while (queue_is_full(queue)) {
        pthread_cond_wait(&queue->not_full, &queue->lock);
    }

    queue->items[queue->tail] = item;
    queue->tail = (queue->tail + 1) % QUEUE_SIZE;

    pthread_cond_signal(&queue->not_empty);
    pthread_mutex_unlock(&queue->lock);
}

int queue_dequeue(queue_t *queue) {
    int item;

    pthread_mutex_lock(&queue->lock);

    while (queue_is_empty(queue)) {
        pthread_cond_wait(&queue->not_empty, &queue->lock);
    }

    item = queue->items[queue->head];
    queue->head = (queue->head + 1) % QUEUE_SIZE;

    pthread_cond_signal(&queue->not_full);
    pthread_mutex_unlock(&queue->lock);

    return item;
}

void *producer(void *arg) {
    queue_t *queue = (queue_t *)arg;
    int i;

    for (i = 0; i < 10; i++) {
        queue_enqueue(queue, i);
        printf("Produced: %d\n", i);
    }

    return NULL;
}

void *consumer(void *arg) {
    queue_t *queue = (queue_t *)arg;
    int item;

    while (1) {
        item = queue_dequeue(queue);
        printf("Consumed: %d\n", item);
    }

    return NULL;
}

int main() {
    queue_t queue;
    pthread_t producer_thread, consumer_thread;

    queue_init(&queue);

    pthread_create(&producer_thread, NULL, producer, &queue);
    pthread_create(&consumer_thread, NULL, consumer, &queue);

    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    queue_destroy(&queue);

    return 0;
}