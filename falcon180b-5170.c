//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_TASKS 100

int task_queue[MAX_TASKS];
int front = -1, rear = -1;

sem_t mutex;
sem_t empty;
sem_t full;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, 1);
    sem_init(&full, 0, 0);
}

void enqueue_task(int task) {
    sem_wait(&mutex);
    if (rear == MAX_TASKS - 1) {
        printf("Task queue is full\n");
        sem_post(&mutex);
        return;
    }
    if (front == -1 && rear == -1) {
        front = 0;
    }
    rear++;
    task_queue[rear] = task;
    printf("Task %d enqueued\n", task);
    sem_post(&mutex);
    sem_post(&empty);
}

int dequeue_task() {
    int task;
    sem_wait(&mutex);
    if (front == -1 || front > rear) {
        printf("Task queue is empty\n");
        sem_post(&mutex);
        return -1;
    }
    task = task_queue[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front++;
    }
    printf("Task %d dequeued\n", task);
    sem_post(&mutex);
    return task;
}

void* thread_func(void* arg) {
    int task;
    while (1) {
        sem_wait(&full);
        sem_wait(&mutex);
        task = dequeue_task();
        if (task == -1) {
            sem_post(&mutex);
            break;
        }
        printf("Thread %d executing task %d\n", (int)arg, task);
        sleep(1);
        sem_post(&empty);
        sem_post(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i;

    init_semaphores();

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*)i);
    }

    for (i = 0; i < MAX_TASKS; i++) {
        enqueue_task(i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}