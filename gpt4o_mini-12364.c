//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_CUSTOMERS 5
#define NUM_WAITERS 2
#define ORDER_SIZE 3

typedef struct {
    int orderId;
    char order[ORDER_SIZE][30];
} Order;

Order orders[NUM_CUSTOMERS];
int orderIndex = 0;

pthread_mutex_t lock;
pthread_cond_t orderReady;

void* customer(void* arg) {
    int customerId = *((int*)arg);
    printf("Customer %d: Placing order...\n", customerId);

    // Simulating order preparation
    sleep(rand() % 3 + 1);
    sprintf(orders[orderIndex].order[0], "Burger for Customer %d", customerId);
    sprintf(orders[orderIndex].order[1], "Fries for Customer %d", customerId);
    sprintf(orders[orderIndex].order[2], "Drink for Customer %d", customerId);
    orders[orderIndex].orderId = orderIndex;

    // Lock the mutex before updating the order index
    pthread_mutex_lock(&lock);
    orderIndex++;
    pthread_cond_signal(&orderReady);
    pthread_mutex_unlock(&lock);

    return NULL;
}

void* waiter(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);

        // Wait until an order is ready
        while (orderIndex == 0) {
            pthread_cond_wait(&orderReady, &lock);
        }

        // Process the order
        orderIndex--;
        Order currentOrder = orders[orderIndex];
        pthread_mutex_unlock(&lock);

        // Serve the order
        printf("Waiter: Serving Order %d\n", currentOrder.orderId);
        for (int i = 0; i < ORDER_SIZE; i++) {
            printf(" - %s\n", currentOrder.order[i]);
        }
        sleep(rand() % 2 + 1);
    }
    return NULL;
}

int main() {
    pthread_t customers[NUM_CUSTOMERS];
    pthread_t waiters[NUM_WAITERS];
    int customerIds[NUM_CUSTOMERS];
    
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&orderReady, NULL);

    // Create waiter threads
    for (int i = 0; i < NUM_WAITERS; i++) {
        pthread_create(&waiters[i], NULL, waiter, NULL);
    }

    // Create customer threads
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        customerIds[i] = i + 1; // Customer IDs start from 1
        pthread_create(&customers[i], NULL, customer, (void*)&customerIds[i]);
    }

    // Join customer threads
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_join(customers[i], NULL);
    }

    // Cleanup: This will also signal the waiters to stop if no orders are remaining
    pthread_mutex_lock(&lock);
    orderIndex = -1; // Indicating no more orders
    pthread_cond_broadcast(&orderReady);
    pthread_mutex_unlock(&lock);

    // Join waiter threads (Indefinite loop in waiter, so terminating them is tricky)
    for (int i = 0; i < NUM_WAITERS; i++) {
        pthread_cancel(waiters[i]);
        pthread_join(waiters[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&orderReady);

    printf("All orders processed. Exiting program!\n");

    return 0;
}