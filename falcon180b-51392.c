//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the store
#define MAX_SIZE 100

// Define the structure of a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define the structure of the store
typedef struct {
    Product products[MAX_SIZE];
    int size;
} Store;

// Initialize the store with an empty list of products
void initStore(Store *store) {
    store->size = 0;
}

// Add a product to the store
void addProduct(Store *store, Product product) {
    if (store->size == MAX_SIZE) {
        printf("The store is full.\n");
        return;
    }
    store->products[store->size] = product;
    store->size++;
}

// Remove a product from the store
void removeProduct(Store *store, char name[50]) {
    int i;
    for (i = 0; i < store->size; i++) {
        if (strcmp(store->products[i].name, name) == 0) {
            store->size--;
            while (i < store->size) {
                store->products[i] = store->products[i+1];
                i++;
            }
            break;
        }
    }
}

// Print the list of products in the store
void printStore(Store store) {
    int i;
    for (i = 0; i < store.size; i++) {
        printf("%s - %d units - $%.2f\n", store.products[i].name, store.products[i].quantity, store.products[i].price);
    }
}

// Main function
int main() {
    Store store;
    initStore(&store);
    addProduct(&store, (Product) {"Aspirin", 100, 0.50});
    addProduct(&store, (Product) {"Ibuprofen", 50, 0.75});
    addProduct(&store, (Product) {"Paracetamol", 200, 1.00});
    printStore(store);
    removeProduct(&store, "Aspirin");
    printStore(store);
    return 0;
}