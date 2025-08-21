//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
} Range;

void *sum_thread(void *param) {
    Range *range = param;
    int sum = 0;

    for (int i = range->start; i <= range->end; i++) {
        sum += i;
    }

    pthread_exit(0);
}

int main() {
    srand(time(NULL));

    int numbers[MAX_NUMBERS];

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 1000;
    }

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        Range range;
        range.start = i * MAX_NUMBERS / MAX_THREADS;
        range.end = (i + 1) * MAX_NUMBERS / MAX_THREADS - 1;

        pthread_create(&threads[i], NULL, sum_thread, &range);
    }

    int total_sum = 0;

    for (int i = 0; i < MAX_THREADS; i++) {
        void *result;
        pthread_join(threads[i], &result);

        total_sum += *((int *) result);
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}