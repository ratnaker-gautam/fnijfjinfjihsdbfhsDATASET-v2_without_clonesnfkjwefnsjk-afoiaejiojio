//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 4
#define MAX_NUMBERS 1000

int numbers[MAX_NUMBERS];
int num_generated = 0;

sem_t mutex;
sem_t done;

void generate_fibonacci(int id) {
    int count = 0;
    int previous = 0;
    int current = 1;

    while (count < 50) {
        sem_wait(&mutex);
        numbers[num_generated] = current;
        num_generated++;
        sem_post(&mutex);

        if (id == 0) {
            printf("Thread %d generated number %d\n", id, current);
        }

        current = previous + current;
        previous = current - previous;
        count++;
    }

    sem_post(&done);
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    sem_init(&mutex, 0, 1);
    sem_init(&done, 0, 0);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_fibonacci, (void *)i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have finished.\n");

    return 0;
}