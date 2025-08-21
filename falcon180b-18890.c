//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_PRODUCTS 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} product_t;

product_t products[MAX_PRODUCTS];
int num_products = 0;

pthread_mutex_t product_mutex = PTHREAD_MUTEX_INITIALIZER;

void add_product(product_t product) {
    pthread_mutex_lock(&product_mutex);
    if (num_products < MAX_PRODUCTS) {
        products[num_products++] = product;
    } else {
        printf("Error: Maximum number of products reached.\n");
    }
    pthread_mutex_unlock(&product_mutex);
}

void display_products() {
    pthread_mutex_lock(&product_mutex);
    printf("Product ID | Name | Quantity | Price\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d | %s | %d | %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
    pthread_mutex_unlock(&product_mutex);
}

void *thread_display_products(void *arg) {
    while (1) {
        display_products();
        sleep(5);
    }
    return NULL;
}

int main() {
    pthread_t display_thread;

    add_product((product_t) {1, "Apple", 100, 0.50});
    add_product((product_t) {2, "Banana", 200, 0.25});

    pthread_create(&display_thread, NULL, thread_display_products, NULL);

    while (1) {
        add_product((product_t) {num_products + 1, "Cherry", 300, 0.75});
        sleep(10);
    }

    return 0;
}