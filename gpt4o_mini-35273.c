//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define MAX_NUMBER 20

typedef struct {
    int number;
    unsigned long long result;
} FactorialArgs;

void* calculate_factorial(void* args) {
    FactorialArgs* factorialArgs = (FactorialArgs*) args;
    factorialArgs->result = 1;

    for (int i = 1; i <= factorialArgs->number; i++) {
        factorialArgs->result *= i; // Simple multiplication
    }

    return NULL;
}

int main() {
    printf("Welcome to the Factorial Calculator!\n");
    printf("We will calculate factorials using multiple threads.\n\n");

    pthread_t threads[NUM_THREADS];
    FactorialArgs factorials[NUM_THREADS];
    int numbers[NUM_THREADS] = {5, 10, 15, 20 }; // Factorials we are interested in

    // Measure the time taken for calculations
    clock_t start = clock();

    for (int i = 0; i < NUM_THREADS; i++) {
        factorials[i].number = numbers[i];
        pthread_create(&threads[i], NULL, calculate_factorial, (void*) &factorials[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Factorial of %d is: %llu\n", factorials[i].number, factorials[i].result);
    }

    clock_t end = clock();
    double cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("\nTime taken to compute: %f seconds\n", cpu_time_used);

    return 0;
}