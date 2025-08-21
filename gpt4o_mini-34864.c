//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_NUM 10 // Max number to calculate factorial
#define NUM_THREADS 5 // Number of threads to use

typedef struct {
    int number;
    unsigned long long result;
} FactorialTask;

pthread_mutex_t mutex;

void* calculate_factorial(void* args) {
    FactorialTask* task = (FactorialTask*)args;
    unsigned long long factorial = 1;

    // Calculate factorial
    for(int i = 1; i <= task->number; i++) {
        factorial *= i;
    }

    // Lock mutex for thread-safe output
    pthread_mutex_lock(&mutex);
    task->result = factorial;
    printf("Factorial of %d is %llu\n", task->number, task->result);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    FactorialTask tasks[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);

    // Create and run threads for factorial calculations
    for (int i = 0; i < NUM_THREADS; i++) {
        tasks[i].number = i + 1;  // We calculate factorials from 1 to NUM_THREADS
        tasks[i].result = 0;

        if (pthread_create(&threads[i], NULL, calculate_factorial, &tasks[i]) != 0) {
            fprintf(stderr, "Error creating thread for number %d\n", tasks[i].number);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}