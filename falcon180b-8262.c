//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PRODUCTS 1000 // maximum number of products
#define MAX_THREADS 10 // maximum number of threads
#define MAX_NAME_LEN 50 // maximum length of product name

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int quantity;
} Product;

Product products[MAX_PRODUCTS]; // array of products
int num_products = 0; // number of products currently in inventory

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER; // mutex for thread synchronization

void *thread_func(void *arg) {
    int thread_id = *(int *) arg; // get thread ID from argument
    char thread_name[MAX_NAME_LEN]; // buffer for thread name
    sprintf(thread_name, "Thread %d", thread_id);
    pthread_setname_np(pthread_self(), thread_name); // set thread name

    while (1) {
        pthread_mutex_lock(&lock); // lock mutex
        int i;
        for (i = 0; i < num_products; i++) {
            if (products[i].quantity == 0) { // if product is out of stock
                printf("Thread %d: Product %s is out of stock\n", thread_id, products[i].name);
            }
        }
        pthread_mutex_unlock(&lock); // unlock mutex
        sleep(1); // sleep for 1 second
    }

    return NULL;
}

int main() {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        products[i].id = i;
        strcpy(products[i].name, "Product ");
        sprintf(&products[i].name[8], "%d", i);
        products[i].quantity = 10;
        num_products++;
    }

    int num_threads = 3; // number of threads to create
    pthread_t threads[MAX_THREADS]; // array of thread IDs
    int thread_ids[MAX_THREADS]; // array of thread IDs

    for (i = 0; i < num_threads; i++) {
        thread_ids[i] = i; // assign thread ID
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]); // create thread
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL); // join thread
    }

    return 0;
}