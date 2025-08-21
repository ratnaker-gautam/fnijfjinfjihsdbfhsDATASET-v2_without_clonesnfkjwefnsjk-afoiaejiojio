//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THREADS 8
#define MAX_ITEMS 1000000

typedef struct {
    int id;
    int start;
    int end;
    int sum;
} ThreadData;

void *sum_range(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int i, sum = 0;

    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    data->sum = sum;

    return NULL;
}

int main() {
    int i, num_threads = 1;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];
    int items_per_thread = MAX_ITEMS / num_threads;
    int start_index, end_index;
    int total_sum = 0;
    struct timespec start_time, end_time;

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    if (num_threads > MAX_THREADS || num_threads <= 1) {
        printf("Invalid number of threads.\n");
        return 1;
    }

    srand(time(NULL));

    for (i = 0; i < num_threads; i++) {
        start_index = i * items_per_thread;
        end_index = (i == num_threads - 1)? MAX_ITEMS - 1 : (i + 1) * items_per_thread - 1;

        data[i].id = i + 1;
        data[i].start = start_index;
        data[i].end = end_index;
        data[i].sum = 0;

        pthread_create(&threads[i], NULL, sum_range, &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < num_threads; i++) {
        total_sum += data[i].sum;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}