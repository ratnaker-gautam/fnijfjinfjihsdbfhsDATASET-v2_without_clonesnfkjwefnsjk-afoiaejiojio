//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *sum_thread(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int start = data->start;
    int end = data->end;
    int sum = 0;

    for (int i = start; i <= end; i++) {
        sum += i;
    }

    pthread_exit((void *) sum);
}

int main() {
    int arr[MAX_SIZE];
    int i;
    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    int chunk_size = MAX_SIZE / NUM_THREADS;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start = i * chunk_size;
        data[i].end = (i == NUM_THREADS - 1)? MAX_SIZE - 1 : (i + 1) * chunk_size - 1;

        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    int total_sum = 0;

    for (i = 0; i < NUM_THREADS; i++) {
        void *result;
        pthread_join(threads[i], &result);
        total_sum += *(int *) result;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}