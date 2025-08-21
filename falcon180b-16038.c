//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_THREADS 4

struct number {
    int value;
    int sum;
};

void *sum_thread(void *arg) {
    struct number *numbers = (struct number *) arg;
    int thread_sum = 0;

    for (int i = 0; i < MAX_NUMBERS / MAX_THREADS; i++) {
        thread_sum += numbers[i].value;
    }

    numbers[MAX_NUMBERS / MAX_THREADS].sum = thread_sum;

    return NULL;
}

int main() {
    struct number numbers[MAX_NUMBERS];

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i].value = i;
    }

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, (void *) &numbers[i * MAX_NUMBERS / MAX_THREADS]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < MAX_NUMBERS; i++) {
        total_sum += numbers[i].sum;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}