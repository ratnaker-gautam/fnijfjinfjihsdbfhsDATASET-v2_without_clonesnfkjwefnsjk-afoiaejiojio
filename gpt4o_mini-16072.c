//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_CUSTOMERS 5
#define NUM_TELLERS 2

pthread_mutex_t mutex;
pthread_cond_t cond_var;

int waiting_customers = 0;

void* customer(void* id);
void* teller(void* id);
void serve_customer(int id);
void simulate_waiting(int customer_id);

int main() {
    pthread_t customers[NUM_CUSTOMERS];
    pthread_t tellers[NUM_TELLERS];

    // Initialize mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond_var, NULL);

    // Create teller threads
    for (int i = 0; i < NUM_TELLERS; i++) {
        pthread_create(&tellers[i], NULL, teller, (void*)(intptr_t)i);
    }

    // Create customer threads
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_create(&customers[i], NULL, customer, (void*)(intptr_t)i);
    }

    // Wait for all customer threads to finish
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_join(customers[i], NULL);
    }

    // Cancel teller threads as customers are all served
    for (int i = 0; i < NUM_TELLERS; i++) {
        pthread_cancel(tellers[i]);
    }

    // Clean up resources
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond_var);

    return 0;
}

void* customer(void* id) {
    int customer_id = (int)(intptr_t)id;

    printf("Customer %d is arriving...\n", customer_id);
    simulate_waiting(customer_id);

    pthread_mutex_lock(&mutex);
    waiting_customers++;
    printf("Customer %d is waiting. Total waiting: %d\n", customer_id, waiting_customers);
    
    // Wake a teller if any is available
    pthread_cond_signal(&cond_var);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void* teller(void* id) {
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Wait until there is a customer
        while (waiting_customers == 0) {
            pthread_cond_wait(&cond_var, &mutex);
        }

        // Serve a customer
        waiting_customers--;
        int customer_being_served = rand() % NUM_CUSTOMERS; // Simulate serving a random customer
        printf("Teller %ld is serving Customer %d. Total waiting: %d\n", (long)id, customer_being_served, waiting_customers);
        
        pthread_mutex_unlock(&mutex);
        
        serve_customer(customer_being_served);
    }
}

void serve_customer(int id) {
    // Simulate time taken to serve
    sleep(2); // Serving takes 2 seconds
    printf("Customer %d has been served.\n", id);
}

void simulate_waiting(int customer_id) {
    // Simulate the time taken for the customer to reach bank (1 second)
    sleep(1);
}