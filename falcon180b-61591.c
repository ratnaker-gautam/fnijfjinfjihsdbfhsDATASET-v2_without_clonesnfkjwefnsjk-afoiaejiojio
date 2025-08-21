//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_NUM 1000000

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Flag to indicate if a prime number has been found
int prime_found = 0;

// Function to check if a number is prime
int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }
    for (int i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

// Function executed by each thread
void* run(void* arg) {
    int thread_id = *((int*) arg);
    int start_num = thread_id * MAX_NUM / NUM_THREADS;
    int end_num = (thread_id + 1) * MAX_NUM / NUM_THREADS;

    for (int i = start_num; i <= end_num; i++) {
        if (is_prime(i)) {
            // Lock mutex before updating shared variable
            pthread_mutex_lock(&mutex);
            prime_found = 1;
            printf("Thread %d found prime number: %d\n", thread_id, i);
            pthread_mutex_unlock(&mutex);
            break;
        }
    }

    return NULL;
}

// Main function
int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, run, &ids[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}