//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_WAITING_TIME 10
#define MAX_NUM_OF_THREADS 10

typedef struct {
    int id;
    char name[20];
    int waiting_time;
} Thread;

typedef struct {
    int num_of_threads;
    pthread_t threads[MAX_NUM_OF_THREADS];
    sem_t mutex;
    sem_t full;
    sem_t empty;
} Queue;

void *thread_func(void *arg) {
    Thread *thread = (Thread *) arg;
    printf("Thread %d (%s) is waiting for %d seconds...\n", thread->id, thread->name, thread->waiting_time);
    sleep(thread->waiting_time);
    printf("Thread %d (%s) finished waiting.\n", thread->id, thread->name);
    return NULL;
}

void init_queue(Queue *q) {
    q->num_of_threads = 0;
    sem_init(&q->mutex, 0, 1);
    sem_init(&q->full, 0, 0);
    sem_init(&q->empty, 0, MAX_NUM_OF_THREADS);
}

int enqueue(Queue *q, Thread *thread) {
    if (q->num_of_threads >= MAX_NUM_OF_THREADS) {
        printf("Queue is full.\n");
        return -1;
    }
    sem_wait(&q->empty);
    sem_wait(&q->mutex);
    q->threads[q->num_of_threads++] = thread->id;
    sem_post(&q->mutex);
    sem_post(&q->full);
    printf("Thread %d (%s) enqueued.\n", thread->id, thread->name);
    return 0;
}

int dequeue(Queue *q) {
    int thread_id;
    if (q->num_of_threads == 0) {
        printf("Queue is empty.\n");
        return -1;
    }
    sem_wait(&q->full);
    sem_wait(&q->mutex);
    thread_id = q->threads[--q->num_of_threads];
    sem_post(&q->mutex);
    sem_post(&q->empty);
    printf("Thread %d dequeued.\n", thread_id);
    return 0;
}

int main() {
    Queue q;
    init_queue(&q);

    Thread threads[] = {
        {1, "Thread 1", 5},
        {2, "Thread 2", 3},
        {3, "Thread 3", 7},
        {4, "Thread 4", 2},
        {5, "Thread 5", 8},
        {6, "Thread 6", 1},
        {7, "Thread 7", 6},
        {8, "Thread 8", 4},
        {9, "Thread 9", 9},
        {10, "Thread 10", 10}
    };

    for (int i = 0; i < sizeof(threads) / sizeof(Thread); i++) {
        pthread_create(&q.threads[i], NULL, thread_func, &threads[i]);
    }

    for (int i = 0; i < sizeof(threads) / sizeof(Thread); i++) {
        pthread_join(q.threads[i], NULL);
    }

    return 0;
}