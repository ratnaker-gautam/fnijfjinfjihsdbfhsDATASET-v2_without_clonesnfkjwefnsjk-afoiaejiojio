//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define MAX_CUSTOMERS 10
#define MAX_ORDERS 5

sem_t order_queue;
sem_t cook_ready;
sem_t waiter_ready;

typedef struct {
    int id;
    int orders[MAX_ORDERS];
    int order_count;
} Customer;

typedef struct {
    int id;
} Cook;

typedef struct {
    int id;
} Waiter;

Customer customers[MAX_CUSTOMERS];
Cook cooks[3];
Waiter waiters[3];

void* customer_thread(void* arg) {
    Customer* customer = (Customer*)arg;
    
    for (int i = 0; i < MAX_ORDERS; i++) {
        sleep(rand() % 3 + 1); // Simulate time to think about order
        customer->orders[customer->order_count] = rand() % 5 + 1; // Order a dish (1 to 5)
        customer->order_count++;
        
        printf("Customer %d placed order for dish %d\n", customer->id, customer->orders[customer->order_count - 1]);
        
        sem_post(&order_queue); // Notify that an order is ready
        sem_wait(&waiter_ready); // Wait for a waiter to serve
    }
    
    return NULL;
}

void* cook_thread(void* arg) {
    Cook* cook = (Cook*)arg;

    while (1) {
        sem_wait(&order_queue); // Wait for an order
        
        // Simulate cooking time
        int cooking_time = rand() % 3 + 1;
        printf("Cook %d is preparing a dish\n", cook->id);
        sleep(cooking_time);
        
        printf("Cook %d finished a dish and calls the waiter\n", cook->id);
        sem_post(&waiter_ready); // Notify a waiter that a dish is ready
    }
    
    return NULL;
}

void* waiter_thread(void* arg) {
    Waiter* waiter = (Waiter*)arg;

    while (1) {
        sem_wait(&waiter_ready); // Wait for a dish to serve
        
        // Simulate serving time
        int serving_time = rand() % 2 + 1;
        printf("Waiter %d is serving a dish\n", waiter->id);
        sleep(serving_time);
        
        printf("Waiter %d has served a dish\n", waiter->id);
        sem_post(&waiter_ready); // Notify that the dish has been served
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    
    sem_init(&order_queue, 0, 0);
    sem_init(&cook_ready, 0, 1);
    sem_init(&waiter_ready, 0, 0);
    
    pthread_t customer_threads[MAX_CUSTOMERS];
    pthread_t cook_threads[3];
    pthread_t waiter_threads[3];

    // Create customer threads
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].id = i + 1;
        customers[i].order_count = 0;
        pthread_create(&customer_threads[i], NULL, customer_thread, &customers[i]);
    }

    // Create cook threads
    for (int i = 0; i < 3; i++) {
        cooks[i].id = i + 1;
        pthread_create(&cook_threads[i], NULL, cook_thread, &cooks[i]);
    }

    // Create waiter threads
    for (int i = 0; i < 3; i++) {
        waiters[i].id = i + 1;
        pthread_create(&waiter_threads[i], NULL, waiter_thread, &waiters[i]);
    }

    // Wait for customer threads to finish
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        pthread_join(customer_threads[i], NULL);
    }

    // Assuming cook and waiter threads run indefinitely; in a real program,
    // we should have a way to gracefully terminate them.

    sem_destroy(&order_queue);
    sem_destroy(&cook_ready);
    sem_destroy(&waiter_ready);
    
    return 0;
}