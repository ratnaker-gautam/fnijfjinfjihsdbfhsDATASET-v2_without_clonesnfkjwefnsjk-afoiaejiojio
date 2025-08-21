//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *sum_thread(void *arg) {
    thread_data *data = (thread_data *) arg;
    int start = data->start;
    int end = data->end;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += i;
    }

    pthread_exit(sum);
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];
    int i, j, sum = 0;
    time_t start_time, end_time;

    for (i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].start = (int) (MAX_SIZE / num_threads) * i;
        data[i].end = (int) (MAX_SIZE / num_threads) * (i + 1);
    }

    time(&start_time);
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    time(&end_time);
    sum = 0;

    for (i = 0; i < num_threads; i++) {
        sum += data[i].start;
    }

    printf("Threads: %d\n", num_threads);
    printf("Sum: %d\n", sum);
    printf("Time: %ld seconds\n", end_time - start_time);

    return 0;
}