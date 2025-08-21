//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *sum_thread(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int sum = 0;
    int i;

    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    pthread_exit(sum);
}

int main() {
    int i, num_threads = 1;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];
    int array[MAX_SIZE] = {0};
    int total_sum = 0;
    int chunk_size = MAX_SIZE / num_threads;

    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        array[i] = rand() % 100;
    }

    printf("Array created with %d elements.\n", MAX_SIZE);

    getchar();

    for (i = 0; i < num_threads; i++) {
        data[i].id = i + 1;
        data[i].start = i * chunk_size;
        data[i].end = (i == num_threads - 1)? MAX_SIZE - 1 : (i + 1) * chunk_size - 1;

        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], &total_sum);
        printf("Thread %d calculated sum: %d\n", data[i].id, total_sum);
        total_sum = 0;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}