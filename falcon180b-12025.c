//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_ITEMS 100

// Global variables
int item_count = 0;
int item_list[MAX_ITEMS];
int total_sales = 0;
int num_customers = 0;

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function prototypes
void *customer(void *param);
void *sales_report(void *param);

// Main function
int main() {
    // Create threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, customer, NULL);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print sales report
    pthread_t report_thread;
    pthread_create(&report_thread, NULL, sales_report, NULL);
    pthread_join(report_thread, NULL);

    return 0;
}

// Customer thread function
void *customer(void *param) {
    // Random delay before entering critical section
    int delay = rand() % 5;
    sleep(delay);

    // Lock mutex before entering critical section
    pthread_mutex_lock(&mutex);

    // Add item to inventory
    int item_id = rand() % MAX_ITEMS;
    if (item_list[item_id] == 0) {
        item_list[item_id] = 1;
        item_count++;
    }

    // Unlock mutex after critical section
    pthread_mutex_unlock(&mutex);

    // Random delay before leaving program
    delay = rand() % 5;
    sleep(delay);

    return NULL;
}

// Sales report thread function
void *sales_report(void *param) {
    // Lock mutex before accessing shared variables
    pthread_mutex_lock(&mutex);

    // Calculate total sales and number of customers
    int sales_per_item = total_sales / item_count;
    total_sales = 0;
    num_customers = 0;

    // Unlock mutex after accessing shared variables
    pthread_mutex_unlock(&mutex);

    // Print sales report
    printf("Sales Report:\n");
    printf("Total Sales: $%d\n", total_sales);
    printf("Average Sales per Item: $%d\n", sales_per_item);
    printf("Number of Customers: %d\n", num_customers);

    return NULL;
}