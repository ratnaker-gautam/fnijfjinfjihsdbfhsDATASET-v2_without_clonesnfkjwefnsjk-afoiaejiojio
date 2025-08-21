//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4
#define MAX_NUMBERS 1000000

int numbers[MAX_NUMBERS];
int results[MAX_NUMBERS];

void *sum_thread(void *arg) {
    int start = (int) arg;
    int end = start + MAX_NUMBERS / NUM_THREADS;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += numbers[i];
    }

    results[start / MAX_NUMBERS] = sum;
    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        int start = i * MAX_NUMBERS / NUM_THREADS;
        int end = (i == NUM_THREADS - 1)? MAX_NUMBERS : (i + 1) * MAX_NUMBERS / NUM_THREADS;
        pthread_create(&threads[i], NULL, sum_thread, (void *) start);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < MAX_NUMBERS / NUM_THREADS; i++) {
        total_sum += results[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}