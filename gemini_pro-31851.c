//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define QUEUE_SIZE 10

typedef struct {
    int data[QUEUE_SIZE];
    int head;
    int tail;
    int count;
    pthread_mutex_t lock;
    pthread_cond_t cond_not_empty;
    pthread_cond_t cond_not_full;
} bounded_queue;

bounded_queue *create_queue() {
    bounded_queue *queue = malloc(sizeof(bounded_queue));
    if (queue == NULL) {
        perror("malloc");
        return NULL;
    }
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->cond_not_empty, NULL);
    pthread_cond_init(&queue->cond_not_full, NULL);
    return queue;
}

void destroy_queue(bounded_queue *queue) {
    pthread_mutex_destroy(&queue->lock);
    pthread_cond_destroy(&queue->cond_not_empty);
    pthread_cond_destroy(&queue->cond_not_full);
    free(queue);
}

int enqueue(bounded_queue *queue, int data) {
    pthread_mutex_lock(&queue->lock);
    while (queue->count == QUEUE_SIZE) {
        pthread_cond_wait(&queue->cond_not_full, &queue->lock);
    }
    queue->data[queue->tail] = data;
    queue->tail = (queue->tail + 1) % QUEUE_SIZE;
    queue->count++;
    pthread_cond_signal(&queue->cond_not_empty);
    pthread_mutex_unlock(&queue->lock);
    return 0;
}

int dequeue(bounded_queue *queue, int *data) {
    pthread_mutex_lock(&queue->lock);
    while (queue->count == 0) {
        pthread_cond_wait(&queue->cond_not_empty, &queue->lock);
    }
    *data = queue->data[queue->head];
    queue->head = (queue->head + 1) % QUEUE_SIZE;
    queue->count--;
    pthread_cond_signal(&queue->cond_not_full);
    pthread_mutex_unlock(&queue->lock);
    return 0;
}

int main() {
    bounded_queue *queue = create_queue();
    pthread_t producer_thread, consumer_thread;

    // Producer thread
    void *producer(void *arg) {
        int i;
        for (i = 0; i < 100; i++) {
            enqueue(queue, i);
            printf("Produced %d\n", i);
            usleep(rand() % 100000);
        }
        return NULL;
    }

    // Consumer thread
    void *consumer(void *arg) {
        int data;
        for (data = 0; data < 100; data++) {
            dequeue(queue, &data);
            printf("Consumed %d\n", data);
            usleep(rand() % 100000);
        }
        return NULL;
    }

    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    destroy_queue(queue);
    return 0;
}