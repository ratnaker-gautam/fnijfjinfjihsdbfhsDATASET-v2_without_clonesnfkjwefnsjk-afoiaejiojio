//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Global counter for number of customers
int customer_count = 0;

// Function to be executed by each thread
void *customer(void *arg) {
    int id = *(int *) arg;
    printf("Customer %d arrived\n", id);

    // Lock the mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Wait until there is an available table
    while (customer_count >= 10) {
        printf("Customer %d is waiting for a table\n", id);
        pthread_cond_wait(&cond, &mutex);
    }

    // Increment the customer count and notify other waiting customers
    customer_count++;
    printf("Customer %d got a table\n", id);
    pthread_cond_signal(&cond);

    // Unlock the mutex after leaving critical section
    pthread_mutex_unlock(&mutex);

    // Simulate eating time
    sleep(rand() % 5);

    printf("Customer %d finished eating and left\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {1, 2, 3, 4, 5};

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, customer, &ids[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}