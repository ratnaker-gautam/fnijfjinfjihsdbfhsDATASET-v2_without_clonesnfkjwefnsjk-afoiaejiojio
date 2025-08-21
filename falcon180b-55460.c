//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_NUMBERS 100

int numbers[MAX_NUMBERS];
int num_threads = 0;
int num_numbers = 0;

sem_t mutex;
sem_t num_threads_sem;

void generate_numbers() {
    int i;
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = i;
    }
}

void* print_numbers(void* arg) {
    int i;
    int start_num = *(int*) arg;
    for (i = start_num; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    sem_init(&mutex, 0, 1);
    sem_init(&num_threads_sem, 0, MAX_THREADS);

    generate_numbers();

    for (i = 0; i < num_numbers; i++) {
        pthread_create(&threads[i], NULL, print_numbers, (void*) &i);
    }

    for (i = 0; i < num_numbers; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}