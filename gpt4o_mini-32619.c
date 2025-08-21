//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: cheerful
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_WORKERS 5
#define NUM_CUSTOMERS 20

// Structure to hold worker information
typedef struct {
    int id;
    int tips;
} Worker;

// Global array of workers
Worker workers[NUM_WORKERS];
pthread_mutex_t tipMutex;

// Function to simulate a customer being served lemonade
void* serveCustomer(void* arg) {
    Worker* worker = (Worker*)arg;
    int servedCustomers = 0;

    while (servedCustomers < 4) { // Each worker serves 4 customers
        printf("Worker %d is serving lemonade to a happy customer!\n", worker->id);
        sleep(1); // Simulate time taken to serve a customer

        // Tips given to the worker
        int tip = rand() % 10;
        pthread_mutex_lock(&tipMutex);
        worker->tips += tip;       // Update tips
        pthread_mutex_unlock(&tipMutex);

        printf("Worker %d received a tip of $%d! Current tips: $%d\n\n", 
               worker->id, tip, worker->tips);
        servedCustomers++;
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_WORKERS];
    pthread_mutex_init(&tipMutex, NULL);

    // Initialize workers and create threads
    for (int i = 0; i < NUM_WORKERS; i++) {
        workers[i].id = i + 1;
        workers[i].tips = 0;
        if (pthread_create(&threads[i], NULL, serveCustomer, &workers[i]) != 0) {
            fprintf(stderr, "Error creating thread for worker %d\n", i + 1);
            return 1;
        }
    }

    // Join threads after completion
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display final tips of all workers
    printf("\nAll workers have finished serving lemonade! Here are the final tips:\n");
    int totalTips = 0;
    for (int i = 0; i < NUM_WORKERS; i++) {
        printf("Worker %d collected a total tip of $%d!\n", 
               workers[i].id, workers[i].tips);
        totalTips += workers[i].tips;
    }

    printf("\nTotal tips collected by all workers: $%d!\n", totalTips);
    printf("Thanks for visiting our cheerful lemonade stand!\n");

    pthread_mutex_destroy(&tipMutex);
    return 0;
}