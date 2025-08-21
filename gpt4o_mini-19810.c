//GPT-4o-mini DATASET v1.0 Category: Product Inventory System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_PRODUCTS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int quantity;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int product_count;
    pthread_mutex_t lock;
} Inventory;

Inventory inventory;

void* add_product(void* arg) {
    Product* new_product = (Product*)arg;

    pthread_mutex_lock(&inventory.lock);
    if (inventory.product_count < MAX_PRODUCTS) {
        inventory.products[inventory.product_count] = *new_product;
        inventory.product_count++;
        printf("Added product: ID=%d, Name=%s, Quantity=%d\n", new_product->id, new_product->name, new_product->quantity);
    } else {
        printf("Inventory is full. Cannot add more products.\n");
    }
    pthread_mutex_unlock(&inventory.lock);

    return NULL;
}

void* update_product(void* arg) {
    Product* update_product = (Product*)arg;

    pthread_mutex_lock(&inventory.lock);
    for (int i = 0; i < inventory.product_count; i++) {
        if (inventory.products[i].id == update_product->id) {
            inventory.products[i].quantity += update_product->quantity;
            printf("Updated product: ID=%d, New Quantity=%d\n", update_product->id, inventory.products[i].quantity);
            break;
        }
    }
    pthread_mutex_unlock(&inventory.lock);

    return NULL;
}

void* display_inventory(void* arg) {
    pthread_mutex_lock(&inventory.lock);
    printf("Current Inventory:\n");
    for (int i = 0; i < inventory.product_count; i++) {
        printf("ID=%d, Name=%s, Quantity=%d\n", inventory.products[i].id, inventory.products[i].name, inventory.products[i].quantity);
    }
    pthread_mutex_unlock(&inventory.lock);

    return NULL;
}

int main() {
    inventory.product_count = 0;
    pthread_mutex_init(&inventory.lock, NULL);

    pthread_t threads[6];
    Product prod1 = {1, "Laptop", 10};
    Product prod2 = {2, "Smartphone", 20};
    Product update1 = {1, "", 5}; // Increase Laptop quantity by 5
    Product update2 = {2, "", -3}; // Decrease Smartphone quantity by 3

    pthread_create(&threads[0], NULL, add_product, (void*)&prod1);
    pthread_create(&threads[1], NULL, add_product, (void*)&prod2);
    pthread_create(&threads[2], NULL, update_product, (void*)&update1);
    pthread_create(&threads[3], NULL, update_product, (void*)&update2);
    pthread_create(&threads[4], NULL, display_inventory, NULL);
    pthread_create(&threads[5], NULL, display_inventory, NULL);

    for (int i = 0; i < 6; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&inventory.lock);
    return 0;
}