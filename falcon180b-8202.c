//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PRODUCTS 100
#define MAX_THREADS 10

typedef struct {
    char name[50];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

pthread_mutex_t product_mutex = PTHREAD_MUTEX_INITIALIZER;

void add_product(Product* product) {
    pthread_mutex_lock(&product_mutex);
    products[num_products] = *product;
    num_products++;
    pthread_mutex_unlock(&product_mutex);
}

void remove_product(int index) {
    pthread_mutex_lock(&product_mutex);
    for (int i = index; i < num_products - 1; i++) {
        products[i] = products[i + 1];
    }
    num_products--;
    pthread_mutex_unlock(&product_mutex);
}

void* inventory_thread(void* arg) {
    int thread_id = *(int*) arg;

    while (1) {
        pthread_mutex_lock(&product_mutex);
        int start_index = thread_id * num_products / MAX_THREADS;
        int end_index = (thread_id + 1) * num_products / MAX_THREADS;
        for (int i = start_index; i < end_index; i++) {
            printf("Thread %d: Product %s has %d units in stock.\n", thread_id, products[i].name, products[i].quantity);
        }
        pthread_mutex_unlock(&product_mutex);

        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, inventory_thread, (void*) &i);
    }

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        char name[50];
        printf("Enter product name: ");
        scanf("%s", name);
        strcpy(products[i].name, name);
        printf("Enter product quantity: ");
        scanf("%d", &products[i].quantity);
        add_product(&products[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}