//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 10
#define MAX_NUMBERS 1000000

int numbers[MAX_NUMBERS];
int count = 0;

struct thread_data {
    int id;
    int start;
    int end;
};

void *sum_thread(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i;
    int sum = 0;

    for (i = data->start; i <= data->end; i++) {
        sum += numbers[i];
    }

    printf("Thread %d calculated sum: %d\n", data->id, sum);

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    printf("Generating %d random numbers between 0 and 99...\n", MAX_NUMBERS);

    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    int chunk_size = MAX_NUMBERS / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start = i * chunk_size;
        data[i].end = (i == NUM_THREADS - 1)? MAX_NUMBERS - 1 : (i + 1) * chunk_size - 1;

        printf("Thread %d will sum numbers from %d to %d\n", data[i].id, data[i].start, data[i].end);

        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total sum: %d\n", count);

    return 0;
}