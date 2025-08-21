//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 5
#define NUM_FACTORS 10

pthread_mutex_t lock;

typedef struct {
    int thread_id;
    int num;
    unsigned long long result;
} thread_data_t;

void *calculate_factorial(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    printf("Thread %d: Calculating factorial of %d\n", data->thread_id, data->num);
    
    unsigned long long factorial = 1;
    for(int i = 1; i <= data->num; i++) {
        factorial *= i;
    }

    pthread_mutex_lock(&lock);
    data->result = factorial;
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    
    // Initialize the mutex
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }

    // Create threads to compute the factorial of the first 'NUM_FACTORS' numbers
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num = i + 1; // Factorials of 1, 2, 3, ... , MAX_THREADS
        thread_data[i].result = 0;

        if (pthread_create(&threads[i], NULL, calculate_factorial, (void *)&thread_data[i])) {
            printf("Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    printf("\nFactorials computed by threads:\n");
    for (int i = 0; i < MAX_THREADS; i++) {
        printf("Factorial of %d is %llu (computed by thread %d)\n", thread_data[i].num, thread_data[i].result, thread_data[i].thread_id);
    }

    // Cleanup
    pthread_mutex_destroy(&lock);
    
    return 0;
}