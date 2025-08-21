//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_THREADS 8

int numbers[MAX_NUMBERS];
int sum = 0;
int num_threads;

void *thread_sum(void *arg) {
    int start = *(int *) arg;
    int end = start + MAX_NUMBERS / num_threads;

    for (int i = start; i < end; i++) {
        sum += numbers[i];
    }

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

    int thread_size = MAX_NUMBERS / num_threads;

    for (int i = 0; i < num_threads; i++) {
        int start = i * thread_size;
        int end = (i == num_threads - 1)? MAX_NUMBERS : (i + 1) * thread_size;

        pthread_create(&threads[i], NULL, thread_sum, (void *) &start);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("The sum is: %d\n", sum);

    return 0;
}