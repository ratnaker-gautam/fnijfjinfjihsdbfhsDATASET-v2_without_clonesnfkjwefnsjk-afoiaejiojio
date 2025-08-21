//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_NUMBERS 100

int numbers[MAX_NUMBERS];
int count;

sem_t mutex;
sem_t empty;
sem_t full;

void init() {
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, 0);
    sem_init(&full, 0, MAX_THREADS - 1);
}

void push(int num) {
    sem_wait(&empty);
    sem_wait(&mutex);
    numbers[count++] = num;
    printf("Pushed %d\n", num);
    sem_post(&mutex);
    sem_post(&full);
}

void pop() {
    sem_wait(&full);
    sem_wait(&mutex);
    printf("Popped %d\n", numbers[--count]);
    sem_post(&mutex);
    sem_post(&empty);
}

void* thread(void* arg) {
    int num = (int) arg;
    push(num);
    pop();
    return NULL;
}

int main() {
    init();
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread, (void*) i);
    }
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);
    return 0;
}