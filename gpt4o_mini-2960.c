//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define MAX_ORDERS 5

// Structure to hold order information
typedef struct {
    int order_id;
    char customer_name[50];
} Order;

// Shared resource
Order orders[MAX_ORDERS];
int order_count = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_var = PTHREAD_COND_INITIALIZER;

// Function to simulate barista preparing coffee
void* barista(void* args) {
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Wait until there are orders
        while (order_count == 0) {
            pthread_cond_wait(&cond_var, &mutex);
        }
        
        // Prepare the order
        Order current_order = orders[--order_count];
        pthread_mutex_unlock(&mutex);
        
        printf("Barista is preparing coffee for %s with Order ID %d...\n", 
               current_order.customer_name, current_order.order_id);
        sleep(2); // Simulate time taken to prepare coffee
        printf("Barista has completed the order for %s!\n\n", current_order.customer_name);
    }
}

// Function to simulate a customer ordering coffee
void* customer(void* args) {
    char* customer_name = (char*)args;

    for (int i = 0; i < MAX_ORDERS; i++) {
        pthread_mutex_lock(&mutex);
        
        // Generate an order
        if (order_count < MAX_ORDERS) {
            Order new_order;
            new_order.order_id = order_count + 1;
            strcpy(new_order.customer_name, customer_name);
            orders[order_count++] = new_order;

            printf("%s has placed an order! Order ID: %d\n", customer_name, new_order.order_id);
            pthread_cond_signal(&cond_var);
        } else {
            printf("Sorry %s, no more orders can be accepted right now!\n", customer_name);
        }
        
        pthread_mutex_unlock(&mutex);
        sleep(rand() % 3 + 1); // Customers order at random intervals
    }
    
    return NULL;
}

int main() {
    pthread_t barista_thread;
    pthread_t customer_threads[MAX_CUSTOMERS];
    char* customers[MAX_CUSTOMERS] = {
        "Alice", "Bob", "Charlie", "Diana", "Ella", 
        "Frank", "Grace", "Henry", "Ivy", "Jack"
    };

    // Start the Barista thread
    pthread_create(&barista_thread, NULL, barista, NULL);
    
    // Start the customer threads
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        pthread_create(&customer_threads[i], NULL, customer, (void*)customers[i]);
    }
    
    // Wait for customer threads to finish
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        pthread_join(customer_threads[i], NULL);
    }
    
    // Stop the Barista thread
    pthread_cancel(barista_thread);
    pthread_join(barista_thread, NULL);

    printf("All customers are done ordering! Barista can take a break now. ☕\n");

    return 0;
}