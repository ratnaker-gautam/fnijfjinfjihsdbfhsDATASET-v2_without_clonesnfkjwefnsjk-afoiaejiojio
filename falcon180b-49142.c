//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_THREADS 8

int numbers[MAX_NUMBERS];
int thread_results[MAX_THREADS];
int thread_ids[MAX_THREADS];
int num_threads;

void *sum_thread(void *arg) {
    int start = *(int *)arg;
    int end = start + MAX_NUMBERS / num_threads;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += numbers[i];
    }

    thread_results[thread_ids[pthread_self()]] = sum;

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    pthread_t threads[MAX_THREADS];
    int ids[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, sum_thread, &ids[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < num_threads; i++) {
        total_sum += thread_results[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}