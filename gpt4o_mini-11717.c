//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX 5    // Maximum number of items in the queue
#define PRODUCER_COUNT 2
#define CONSUMER_COUNT 2
#define ITEMS_TO_PRODUCE 10

typedef struct Queue {
    int items[MAX];
    int front;
    int rear;
    int size;
    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
} Queue;

Queue queue;

void initQueue() {
    queue.front = 0;
    queue.rear = -1;
    queue.size = 0;
    pthread_mutex_init(&queue.mutex, NULL);
    pthread_cond_init(&queue.not_full, NULL);
    pthread_cond_init(&queue.not_empty, NULL);
}

bool isFull(Queue* q) {
    return q->size == MAX;
}

bool isEmpty(Queue* q) {
    return q->size == 0;
}

void enqueue(Queue* q, int item) {
    pthread_mutex_lock(&q->mutex);
    while (isFull(q)) {
        pthread_cond_wait(&q->not_full, &q->mutex);
    }

    q->rear = (q->rear + 1) % MAX;
    q->items[q->rear] = item;
    q->size++;

    printf("Produced: %d, Queue Size: %d\n", item, q->size);
    
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
}

int dequeue(Queue* q) {
    pthread_mutex_lock(&q->mutex);
    while (isEmpty(q)) {
        pthread_cond_wait(&q->not_empty, &q->mutex);
    }

    int item = q->items[q->front];
    q->front = (q->front + 1) % MAX;
    q->size--;
    
    printf("Consumed: %d, Queue Size: %d\n", item, q->size);

    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->mutex);
    return item;
}

void* producer(void* param) {
    int id = *((int*) param);
    for (int i = 0; i < ITEMS_TO_PRODUCE; i++) {
        int item = id * 100 + i; // Unique item based on producer ID
        enqueue(&queue, item);
        sleep(rand() % 2); // Sleep for a bit
    }
    return NULL;
}

void* consumer(void* param) {
    for (int i = 0; i < ITEMS_TO_PRODUCE; i++) {
        dequeue(&queue);
        sleep(rand() % 3); // Sleep for a bit
    }
    return NULL;
}

int main() {
    initQueue();

    pthread_t producers[PRODUCER_COUNT];
    pthread_t consumers[CONSUMER_COUNT];
    int producer_ids[PRODUCER_COUNT] = {1, 2};

    for (int i = 0; i < PRODUCER_COUNT; i++) {
        pthread_create(&producers[i], NULL, producer, &producer_ids[i]);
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

    pthread_mutex_destroy(&queue.mutex);
    pthread_cond_destroy(&queue.not_full);
    pthread_cond_destroy(&queue.not_empty);

    return 0;
}