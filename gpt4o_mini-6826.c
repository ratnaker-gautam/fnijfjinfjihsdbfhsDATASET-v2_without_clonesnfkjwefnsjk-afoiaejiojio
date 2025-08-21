//GPT-4o-mini DATASET v1.0 Category: Queue Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_SIZE 10

typedef struct {
    int items[MAX_SIZE];
    int front;
    int rear;
    int count;
    pthread_mutex_t lock;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
    pthread_mutex_init(&q->lock, NULL);
    pthread_cond_init(&q->not_empty, NULL);
    pthread_cond_init(&q->not_full, NULL);
}

int isFull(Queue *q) {
    return q->count == MAX_SIZE;
}

int isEmpty(Queue *q) {
    return q->count == 0;
}

void enqueue(Queue *q, int item) {
    pthread_mutex_lock(&q->lock);
    
    while (isFull(q)) {
        pthread_cond_wait(&q->not_full, &q->lock);
    }
    
    q->items[q->rear] = item;
    q->rear = (q->rear + 1) % MAX_SIZE;
    q->count++;
    
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->lock);
}

int dequeue(Queue *q) {
    int item;
    pthread_mutex_lock(&q->lock);
    
    while (isEmpty(q)) {
        pthread_cond_wait(&q->not_empty, &q->lock);
    }
    
    item = q->items[q->front];
    q->front = (q->front + 1) % MAX_SIZE;
    q->count--;
    
    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->lock);
    
    return item;
}

void *producer(void *arg) {
    Queue *q = (Queue *)arg;
    for (int i = 0; i < 20; i++) {
        printf("Producing %d\n", i);
        enqueue(q, i);
        sleep(rand() % 2); // Sleep for a random time to simulate work
    }
    return NULL;
}

void *consumer(void *arg) {
    Queue *q = (Queue *)arg;
    for (int i = 0; i < 20; i++) {
        int item = dequeue(q);
        printf("Consuming %d\n", item);
        sleep(rand() % 2); // Sleep for a random time to simulate work
    }
    return NULL;
}

int main() {
    Queue q;
    initQueue(&q);
    
    pthread_t prodThread, consThread;
    
    pthread_create(&prodThread, NULL, producer, (void *)&q);
    pthread_create(&consThread, NULL, consumer, (void *)&q);
    
    pthread_join(prodThread, NULL);
    pthread_join(consThread, NULL);
    
    pthread_mutex_destroy(&q.lock);
    pthread_cond_destroy(&q.not_empty);
    pthread_cond_destroy(&q.not_full);
    
    return 0;
}