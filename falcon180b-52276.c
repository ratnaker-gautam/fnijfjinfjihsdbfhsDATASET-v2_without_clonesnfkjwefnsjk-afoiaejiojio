//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 8
#define MAX_NUMBERS 1000000
#define MAX_VALUE 100000
#define MIN_VALUE 1

typedef struct {
    int start;
    int end;
    int count;
} thread_data;

void *count_numbers(void *args) {
    thread_data *data = (thread_data *) args;
    int count = 0;

    for (int i = data->start; i <= data->end; i++) {
        if (i % 2 == 0) {
            count++;
        }
    }

    data->count = count;

    return NULL;
}

int main() {
    int num_threads = NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < num_threads; i++) {
        data[i].start = rand() % MAX_NUMBERS + 1;
        data[i].end = data[i].start + (MAX_NUMBERS / num_threads) - 1;
        data[i].count = 0;

        pthread_create(&threads[i], NULL, count_numbers, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_count = 0;

    for (int i = 0; i < num_threads; i++) {
        total_count += data[i].count;
    }

    printf("Total count: %d\n", total_count);

    return 0;
}