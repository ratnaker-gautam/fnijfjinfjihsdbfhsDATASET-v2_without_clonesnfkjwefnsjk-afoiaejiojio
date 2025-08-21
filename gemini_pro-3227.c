//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_CUSTOMERS 10
#define NUM_PHARMACISTS 5
#define NUM_MEDICINES 10
#define MAX_REQUEST_SIZE 10

typedef struct {
    int id;
    char name[50];
    int quantity_requested;
    int quantity_fulfilled;
} customer_request_t;

typedef struct {
    int id;
    char name[50];
    int quantity_available;
} medicine_t;

typedef struct {
    sem_t mutex;
    sem_t customer_queue;
    sem_t pharmacist_queue;
    customer_request_t customer_requests[NUM_CUSTOMERS];
    medicine_t medicines[NUM_MEDICINES];
    int num_customers_waiting;
    int num_pharmacists_waiting;
} medical_store_t;

medical_store_t medical_store;

void customer_thread(void *arg) {
    int *customer_id = (int *)arg;

    while (1) {
        // Generate a random request
        customer_request_t request;
        request.id = *customer_id;
        sprintf(request.name, "Customer %d", *customer_id);
        request.quantity_requested = rand() % MAX_REQUEST_SIZE + 1;

        // Add the request to the queue
        sem_wait(&medical_store.mutex);
        medical_store.customer_requests[*customer_id] = request;
        medical_store.num_customers_waiting++;
        sem_post(&medical_store.mutex);

        // Signal a pharmacist
        sem_post(&medical_store.pharmacist_queue);

        // Wait for the request to be fulfilled
        sem_wait(&medical_store.customer_queue);
    }
}

void pharmacist_thread(void *arg) {
    int *pharmacist_id = (int *)arg;

    while (1) {
        // Wait for a customer request
        sem_wait(&medical_store.pharmacist_queue);

        // Find a customer request that can be fulfilled
        int customer_id = -1;
        sem_wait(&medical_store.mutex);
        for (int i = 0; i < NUM_CUSTOMERS; i++) {
            customer_request_t *request = &medical_store.customer_requests[i];
            if (request->quantity_requested > 0) {
                customer_id = i;
                break;
            }
        }
        sem_post(&medical_store.mutex);

        if (customer_id == -1) {
            // No customer requests can be fulfilled
            continue;
        }

        // Fulfill the request
        customer_request_t *request = &medical_store.customer_requests[customer_id];
        for (int i = 0; i < NUM_MEDICINES; i++) {
            medicine_t *medicine = &medical_store.medicines[i];
            if (medicine->quantity_available >= request->quantity_requested) {
                medicine->quantity_available -= request->quantity_requested;
                request->quantity_fulfilled = request->quantity_requested;
                break;
            }
        }

        // Signal the customer that the request has been fulfilled
        sem_post(&medical_store.customer_queue);
    }
}

int main() {
    // Initialize the medical store
    sem_init(&medical_store.mutex, 0, 1);
    sem_init(&medical_store.customer_queue, 0, 0);
    sem_init(&medical_store.pharmacist_queue, 0, 0);
    medical_store.num_customers_waiting = 0;
    medical_store.num_pharmacists_waiting = 0;

    // Initialize the customers
    pthread_t customer_threads[NUM_CUSTOMERS];
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_create(&customer_threads[i], NULL, (void *)customer_thread, (void *)&i);
    }

    // Initialize the pharmacists
    pthread_t pharmacist_threads[NUM_PHARMACISTS];
    for (int i = 0; i < NUM_PHARMACISTS; i++) {
        pthread_create(&pharmacist_threads[i], NULL, (void *)pharmacist_thread, (void *)&i);
    }

    // Join the threads
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_join(customer_threads[i], NULL);
    }

    for (int i = 0; i < NUM_PHARMACISTS; i++) {
        pthread_join(pharmacist_threads[i], NULL);
    }

    // Destroy the semaphores
    sem_destroy(&medical_store.mutex);
    sem_destroy(&medical_store.customer_queue);
    sem_destroy(&medical_store.pharmacist_queue);

    return 0;
}