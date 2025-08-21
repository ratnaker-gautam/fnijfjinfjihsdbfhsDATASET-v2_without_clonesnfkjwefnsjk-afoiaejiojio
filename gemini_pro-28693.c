//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to signal when data is ready
pthread_cond_t cond;

// Shared data
struct {
    double balance;
    int num_transactions;
} shared_data;

// Thread function
void *thread_func(void *arg) {
    // Get the thread ID
    int tid = (int)arg;

    // Generate a random amount to add to the balance
    double amount = (double)rand() / RAND_MAX * 100.0;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Add the amount to the balance
    shared_data.balance += amount;

    // Increment the number of transactions
    shared_data.num_transactions++;

    // Signal that data is ready
    pthread_cond_signal(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Sleep for a random amount of time
    sleep((double)rand() / RAND_MAX * 5.0);

    // Return NULL
    return NULL;
}

int main() {
    // Initialize the shared data
    shared_data.balance = 0.0;
    shared_data.num_transactions = 0;

    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create the threads
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    // Wait for the threads to finish
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    // Print the final balance and number of transactions
    printf("Final balance: %.2f\n", shared_data.balance);
    printf("Number of transactions: %d\n", shared_data.num_transactions);

    return 0;
}