//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_THREADS 8

int numbers[MAX_NUMBERS];
int results[MAX_THREADS];

void generate_numbers() {
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }
}

void* sum_thread(void* arg) {
    int start = *(int*) arg;
    int end = start + (MAX_NUMBERS / MAX_THREADS);
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += numbers[i];
    }

    results[*(int*) arg] = sum;
    return NULL;
}

int main() {
    srand(time(NULL));
    generate_numbers();

    pthread_t threads[MAX_THREADS];
    int thread_args[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_args[i] = i;
        pthread_create(&threads[i], NULL, sum_thread, &thread_args[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < MAX_THREADS; i++) {
        total_sum += results[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}