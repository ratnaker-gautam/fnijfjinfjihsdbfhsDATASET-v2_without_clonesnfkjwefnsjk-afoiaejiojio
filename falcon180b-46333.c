//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_THREADS 8

int numbers[MAX_NUMBERS];
int thread_count;

void *sum_thread(void *arg) {
    int start = (int)arg;
    int sum = 0;

    for (int i = start; i < MAX_NUMBERS; i += thread_count) {
        sum += numbers[i];
    }

    return (void *)sum;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    printf("Enter the number of threads: ");
    scanf("%d", &thread_count);

    pthread_t threads[MAX_THREADS];
    int thread_sums[MAX_THREADS];

    for (int i = 0; i < thread_count; i++) {
        int start = i * (MAX_NUMBERS / thread_count);
        pthread_create(&threads[i], NULL, sum_thread, (void *)start);
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], (void **)&thread_sums[i]);
    }

    int total_sum = 0;

    for (int i = 0; i < thread_count; i++) {
        total_sum += thread_sums[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}