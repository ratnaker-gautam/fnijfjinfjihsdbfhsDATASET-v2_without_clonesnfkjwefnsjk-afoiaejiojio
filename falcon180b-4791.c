//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_BUFFER_SIZE 100

int buffer[MAX_BUFFER_SIZE];
int buffer_size = 0;
int buffer_front = 0;
int buffer_rear = -1;

sem_t mutex;
sem_t empty;
sem_t full;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, MAX_BUFFER_SIZE);
    sem_init(&full, 0, 0);
}

void push(int data) {
    sem_wait(&empty);
    sem_wait(&mutex);

    if (buffer_rear == MAX_BUFFER_SIZE - 1) {
        printf("Buffer is full\n");
        sem_post(&mutex);
        sem_post(&full);
        return;
    }

    buffer_rear++;
    buffer[buffer_rear] = data;
    buffer_size++;
    printf("Pushed data: %d\n", data);

    sem_post(&mutex);
    sem_post(&full);
}

void pop() {
    int data = -1;
    sem_wait(&full);
    sem_wait(&mutex);

    if (buffer_front == -1) {
        printf("Buffer is empty\n");
        sem_post(&mutex);
        sem_post(&empty);
        return;
    }

    data = buffer[buffer_front];
    buffer_front++;
    buffer_size--;
    printf("Popped data: %d\n", data);

    sem_post(&mutex);
    sem_post(&empty);
}

void* thread_function(void* arg) {
    int thread_id = *(int*) arg;

    for (int i = 0; i < 10; i++) {
        push(thread_id + i);
        pop();
    }

    return NULL;
}

int main() {
    init_semaphores();

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void*) &i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}