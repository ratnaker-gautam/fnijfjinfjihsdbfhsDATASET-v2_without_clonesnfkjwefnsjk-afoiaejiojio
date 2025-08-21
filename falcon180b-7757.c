//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_PRODUCTS 100
#define MAX_THREADS 10

typedef struct {
    int id;
    char name[50];
    float price;
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
pthread_mutex_t product_mutex = PTHREAD_MUTEX_INITIALIZER;

void *thread_function(void *arg) {
    int thread_id = *(int *) arg;
    printf("Thread %d started\n", thread_id);

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        pthread_mutex_lock(&product_mutex);
        if (products[i].quantity > 0) {
            products[i].quantity--;
            printf("Thread %d bought product %d: %s\n", thread_id, i, products[i].name);
        }
        pthread_mutex_unlock(&product_mutex);

        sleep(1);
    }

    printf("Thread %d finished\n", thread_id);
    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        products[i].id = i;
        sprintf(products[i].name, "Product %d", i);
        products[i].price = rand() % 100;
        products[i].quantity = rand() % 10 + 1;
    }

    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) &i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}