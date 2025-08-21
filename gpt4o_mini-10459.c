//GPT-4o-mini DATASET v1.0 Category: Product Inventory System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PRODUCTS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int quantity;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int count;
    pthread_mutex_t lock;
} Inventory;

Inventory inventory;

void* addProduct(void* arg) {
    Product* newProduct = (Product*)arg;

    pthread_mutex_lock(&inventory.lock);
    if (inventory.count < MAX_PRODUCTS) {
        inventory.products[inventory.count++] = *newProduct;
        printf("Added product: %s, Quantity: %d\n", newProduct->name, newProduct->quantity);
    } else {
        printf("Inventory full, cannot add product: %s\n", newProduct->name);
    }
    pthread_mutex_unlock(&inventory.lock);
    return NULL;
}

void* viewProducts(void* arg) {
    pthread_mutex_lock(&inventory.lock);
    printf("\nCurrent Inventory:\n");
    for (int i = 0; i < inventory.count; i++) {
        printf("Product: %s, Quantity: %d\n", inventory.products[i].name, inventory.products[i].quantity);
    }
    pthread_mutex_unlock(&inventory.lock);
    return NULL;
}

void* updateProductQuantity(void* arg) {
    char* productName = (char*)arg;

    pthread_mutex_lock(&inventory.lock);
    for (int i = 0; i < inventory.count; i++) {
        if (strcmp(inventory.products[i].name, productName) == 0) {
            inventory.products[i].quantity += 1; // Increment by 1 for demo purpose
            printf("Updated product: %s, New Quantity: %d\n", inventory.products[i].name, inventory.products[i].quantity);
            break;
        }
    }
    pthread_mutex_unlock(&inventory.lock);
    return NULL;
}

void* removeProduct(void* arg) {
    char* productName = (char*)arg;

    pthread_mutex_lock(&inventory.lock);
    for (int i = 0; i < inventory.count; i++) {
        if (strcmp(inventory.products[i].name, productName) == 0) {
            printf("Removed product: %s\n", inventory.products[i].name);
            for (int j = i; j < inventory.count - 1; j++) {
                inventory.products[j] = inventory.products[j + 1];
            }
            inventory.count--;
            break;
        }
    }
    pthread_mutex_unlock(&inventory.lock);
    return NULL;
}

int main() {
    pthread_t threads[5];
    pthread_mutex_init(&inventory.lock, NULL);
    inventory.count = 0;

    Product p1 = {"Laptop", 10};
    Product p2 = {"Mouse", 25};
    Product p3 = {"Keyboard", 15};
    Product p4 = {"Monitor", 5};
    
    // Adding products
    pthread_create(&threads[0], NULL, addProduct, (void*)&p1);
    pthread_create(&threads[1], NULL, addProduct, (void*)&p2);
    pthread_create(&threads[2], NULL, addProduct, (void*)&p3);

    // Wait for the adding threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    // Viewing current products
    pthread_create(&threads[3], NULL, viewProducts, NULL);
    pthread_join(threads[3], NULL);

    // Updating a product quantity
    pthread_create(&threads[4], NULL, updateProductQuantity, "Mouse");
    pthread_join(threads[4], NULL);

    // Removing a product
    pthread_create(&threads[4], NULL, removeProduct, "Keyboard");
    pthread_join(threads[4], NULL);
    
    // Final view of current products
    pthread_create(&threads[3], NULL, viewProducts, NULL);
    pthread_join(threads[3], NULL);
    
    pthread_mutex_destroy(&inventory.lock);
    return 0;
}