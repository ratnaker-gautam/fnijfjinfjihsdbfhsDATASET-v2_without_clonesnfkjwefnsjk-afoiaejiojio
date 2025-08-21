//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define TRUE 1
#define FALSE 0
#define MAX_THREADS 10
#define MAX_REQUESTS 20

pthread_t thread_id[MAX_THREADS];
int thread_count = 0;

int request_queue[MAX_REQUESTS];
int front = 0;
int rear = -1;
sem_t mutex;
sem_t empty;
sem_t full;

void init_mutex() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, MAX_REQUESTS);
    sem_init(&full, 0, 0);
}

void enqueue(int value) {
    sem_wait(&empty);
    sem_wait(&mutex);
    if ((rear + 1) % MAX_REQUESTS == front) {
        printf("Queue is full\n");
        sem_post(&mutex);
        sem_post(&full);
        return;
    }
    else {
        rear = (rear + 1) % MAX_REQUESTS;
        request_queue[rear] = value;
        printf("Enqueued %d\n", value);
        sem_post(&mutex);
        sem_post(&empty);
    }
}

void dequeue() {
    int value;
    sem_wait(&full);
    sem_wait(&mutex);
    if (front == -1 || front > rear) {
        printf("Queue is empty\n");
        sem_post(&mutex);
        sem_post(&empty);
        return;
    }
    else {
        value = request_queue[front];
        front = (front + 1) % MAX_REQUESTS;
        printf("Dequeued %d\n", value);
        sem_post(&mutex);
        sem_post(&full);
    }
}

void* drone_thread(void* arg) {
    int i = *(int*) arg;
    printf("Drone %d started\n", i);
    for (int j = 0; j < 5; j++) {
        enqueue(i*10+j);
        sleep(1);
    }
    return NULL;
}

int main() {
    init_mutex();
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&thread_id[i], NULL, drone_thread, (void*) &i);
        thread_count++;
    }
    for (int i = 0; i < thread_count; i++) {
        pthread_join(thread_id[i], NULL);
    }
    return 0;
}