//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the structure for thread data
typedef struct {
    int id; // Thread ID
    int income; // Monthly income
    int expenses; // Monthly expenses
} thread_data_t;

// Function to be executed by each thread
void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;

    // Calculate the monthly savings
    int savings = data->income - data->expenses;

    // Print the thread ID and monthly savings
    printf("Thread %d has a monthly savings of $%d\n", data->id, savings);

    return NULL;
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create an array of thread data
    thread_data_t thread_data[MAX_THREADS];

    // Populate the thread data array
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].income = rand() % 10000 + 1; // Random monthly income between $1 and $9999
        thread_data[i].expenses = rand() % 10000 + 1; // Random monthly expenses between $1 and $9999
    }

    // Create the threads
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &thread_data[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}