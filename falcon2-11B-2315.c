//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

pthread_mutex_t inventory_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t sales_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t return_lock = PTHREAD_MUTEX_INITIALIZER;

int inventory[100];
int sales[100];
int returns[100];

void *inventory_thread(void *arg) {
    int item_id = (int)arg;
    while (1) {
        // Update inventory for item_id
        pthread_mutex_lock(&inventory_lock);
        inventory[item_id]++;
        pthread_mutex_unlock(&inventory_lock);
        sleep(1);
    }
}

void *sales_thread(void *arg) {
    int item_id = (int)arg;
    while (1) {
        // Record sale for item_id
        pthread_mutex_lock(&sales_lock);
        sales[item_id]++;
        pthread_mutex_unlock(&sales_lock);
        sleep(1);
    }
}

void *return_thread(void *arg) {
    int item_id = (int)arg;
    while (1) {
        // Record return for item_id
        pthread_mutex_lock(&return_lock);
        returns[item_id]++;
        pthread_mutex_unlock(&return_lock);
        sleep(1);
    }
}

int main() {
    pthread_t inventory_thread_id, sales_thread_id, return_thread_id;
    int item_id;

    // Initialize inventory, sales, and returns
    for (int i = 0; i < 100; i++) {
        inventory[i] = 0;
        sales[i] = 0;
        returns[i] = 0;
    }

    // Create threads for inventory, sales, and returns
    pthread_create(&inventory_thread_id, NULL, inventory_thread, (void*)5);
    pthread_create(&sales_thread_id, NULL, sales_thread, (void*)10);
    pthread_create(&return_thread_id, NULL, return_thread, (void*)15);

    // Wait for threads to finish
    pthread_join(inventory_thread_id, NULL);
    pthread_join(sales_thread_id, NULL);
    pthread_join(return_thread_id, NULL);

    // Print results
    printf("Inventory: ");
    for (int i = 0; i < 100; i++) {
        printf("%d ", inventory[i]);
    }
    printf("\nSales: ");
    for (int i = 0; i < 100; i++) {
        printf("%d ", sales[i]);
    }
    printf("\nReturns: ");
    for (int i = 0; i < 100; i++) {
        printf("%d ", returns[i]);
    }
    printf("\n");

    return 0;
}