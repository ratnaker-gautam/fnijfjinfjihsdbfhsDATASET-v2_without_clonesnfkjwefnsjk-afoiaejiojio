//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    int i, sum = 0;

    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    pthread_exit(0);
}

int main() {
    int i, num_threads = 1, max_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    if (num_threads > max_threads) {
        printf("Error: too many threads.\n");
        exit(1);
    }

    int size = MAX_SIZE / num_threads;

    for (i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].start = i * size;
        data[i].end = (i == num_threads - 1)? MAX_SIZE : (i + 1) * size;

        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (i = 0; i < num_threads; i++) {
        total_sum += data[i].end - data[i].start + 1;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}