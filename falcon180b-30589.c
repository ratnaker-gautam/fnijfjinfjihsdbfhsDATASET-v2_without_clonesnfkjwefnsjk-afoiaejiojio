//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_ITEMS 100
#define MAX_THREADS 10
#define MAX_CUSTOMERS 50

typedef struct item {
    int id;
    char name[50];
    int quantity;
    int price;
} Item;

typedef struct customer {
    int id;
    char name[50];
} Customer;

typedef struct thread_data {
    int thread_id;
    int customer_id;
} ThreadData;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

void *customer_thread(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int thread_id = data->thread_id;
    int customer_id = data->customer_id;

    printf("Customer %d has started shopping...\n", customer_id);
    sleep(1);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            items[i].quantity--;
            printf("Customer %d bought item %d (%s) for $%d\n", customer_id, i, items[i].name, items[i].price);
        } else {
            printf("Item %d is out of stock...\n", i);
        }
        sleep(1);
    }

    printf("Customer %d has finished shopping...\n", customer_id);
    pthread_exit(0);
}

int main() {
    int i;

    // Initialize items
    for (i = 0; i < MAX_ITEMS; i++) {
        sprintf(items[i].name, "Item %d", i);
        items[i].id = i;
        items[i].quantity = 10;
        items[i].price = 100;
    }

    // Initialize customers
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        sprintf(customers[i].name, "Customer %d", i);
        customers[i].id = i;
    }

    // Create threads
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i;
        data[i].customer_id = i;
        pthread_create(&threads[i], NULL, customer_thread, &data[i]);
    }

    // Wait for threads to finish
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}