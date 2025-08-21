//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX 10

int arr[MAX];
int front = -1, rear = -1;

sem_t mutex;
sem_t empty, full;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, 1);
    sem_init(&full, 0, 0);
}

void push(int value) {
    sem_wait(&empty);
    sem_wait(&mutex);

    if (rear == MAX - 1) {
        printf("Queue is full\n");
        sem_post(&mutex);
        return;
    }

    if (front == -1) {
        front = 0;
    }

    rear++;
    arr[rear] = value;

    printf("Pushed %d to the queue\n", value);

    sem_post(&mutex);
    sem_post(&full);
}

void pop() {
    int value;
    sem_wait(&full);
    sem_wait(&mutex);

    if (front == -1 || front > rear) {
        printf("Queue is empty\n");
        sem_post(&mutex);
        return;
    }

    value = arr[front];
    arr[front] = 0;

    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front++;
    }

    printf("Popped %d from the queue\n", value);

    sem_post(&mutex);
    sem_post(&empty);
}

void* producer(void* arg) {
    int i;
    for (i = 0; i < 5; i++) {
        push(i * 10);
        sleep(1);
    }

    return NULL;
}

void* consumer(void* arg) {
    int i;
    for (i = 0; i < 5; i++) {
        pop();
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t tid[2];
    int i;

    init_semaphores();

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            pthread_create(&tid[i], NULL, producer, NULL);
        } else {
            pthread_create(&tid[i], NULL, consumer, NULL);
        }
    }

    for (i = 0; i < 2; i++) {
        pthread_join(tid[i], NULL);
    }

    return 0;
}