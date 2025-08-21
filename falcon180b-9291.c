//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_PRODUCTS 100
#define MAX_THREADS 10

typedef struct {
    int id;
    char name[50];
    int quantity;
    int price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

pthread_mutex_t product_mutex = PTHREAD_MUTEX_INITIALIZER;

void add_product(Product* product) {
    pthread_mutex_lock(&product_mutex);
    if (num_products < MAX_PRODUCTS) {
        products[num_products++] = *product;
    }
    pthread_mutex_unlock(&product_mutex);
}

void* thread_function(void* arg) {
    int thread_id = *(int*) arg;
    printf("Thread %d started\n", thread_id);

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        pthread_mutex_lock(&product_mutex);
        if (products[i].id == 0) {
            products[i].id = thread_id;
            products[i].name[0] = 'T';
            products[i].name[1] = 'h';
            products[i].name[2] = 'r';
            products[i].name[3] = 'e';
            products[i].name[4] = 'a';
            products[i].name[5] = 'd';
            products[i].name[6] = '\0';
            products[i].quantity = 10;
            products[i].price = 100;
        } else if (products[i].id == thread_id) {
            products[i].quantity--;
        }
        pthread_mutex_unlock(&product_mutex);

        sleep(1);
    }

    printf("Thread %d finished\n", thread_id);
    return NULL;
}

int main() {
    int num_threads = 5;
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void*) &i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}