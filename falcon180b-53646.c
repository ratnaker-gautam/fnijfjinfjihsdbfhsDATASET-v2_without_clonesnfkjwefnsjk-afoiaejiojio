//Falcon-180B DATASET v1.0 Category: Educational ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_NUMBERS 100

int numbers[MAX_NUMBERS];
int num_threads;
pthread_t threads[NUM_THREADS];

void *sum_even_numbers(void *arg) {
    int start = *(int *) arg;
    int end = start + ((MAX_NUMBERS / NUM_THREADS) - 1);
    int sum = 0;

    for (int i = start; i <= end; i++) {
        if (numbers[i] % 2 == 0) {
            sum += numbers[i];
        }
    }

    pthread_exit((void *) sum);
}

int main(int argc, char **argv) {
    int i;

    // Initialize random seed
    srand(time(NULL));

    // Populate array with random numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    // Determine number of threads based on number of even numbers
    num_threads = 0;
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (numbers[i] % 2 == 0) {
            num_threads++;
        }
    }

    // Create threads
    for (i = 0; i < num_threads; i++) {
        int start = i * (MAX_NUMBERS / num_threads);
        int end = (i == num_threads - 1)? MAX_NUMBERS - 1 : (i + 1) * (MAX_NUMBERS / num_threads) - 1;
        pthread_create(&threads[i], NULL, sum_even_numbers, (void *) &start);
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        void *result;
        pthread_join(threads[i], &result);
        printf("Thread %d calculated sum of even numbers: %d\n", i + 1, *(int *) result);
    }

    return 0;
}