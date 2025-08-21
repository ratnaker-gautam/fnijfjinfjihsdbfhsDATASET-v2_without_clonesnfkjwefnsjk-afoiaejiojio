//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 4
#define MAX_OPERATIONS 10

struct operation {
    int num1;
    int num2;
    int expected;
};

void *calculate(void *arg) {
    struct operation *op = arg;
    int result = op->num1 + op->num2;
    printf("Thread %d: %d + %d = %d\n", pthread_self(), op->num1, op->num2, result);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct operation operations[MAX_OPERATIONS];
    sem_t sem;

    // Initialize semaphore
    sem_init(&sem, 0, MAX_OPERATIONS);

    // Fill operations array with random numbers
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        operations[i].num1 = rand() % 100;
        operations[i].num2 = rand() % 100;
        operations[i].expected = operations[i].num1 + operations[i].num2;
    }

    // Launch threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, calculate, (void *)&operations[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        printf("Result: %d\n", operations[i].expected);
    }

    return 0;
}