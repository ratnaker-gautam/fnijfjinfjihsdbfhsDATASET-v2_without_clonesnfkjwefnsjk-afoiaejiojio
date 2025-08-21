//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: Claude Shannon
// Claude Shannon Medical Store Management System (CSSMS)
// A revolutionary approach to medical store management, inspired by the groundbreaking work of Claude Shannon

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a medical item
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

// Define the structure of a medical store
typedef struct {
    Item items[100];
    int numItems;
} Store;

// Initialize a medical store with some sample items
Store initStore() {
    Store store;
    store.numItems = 0;
    
    strcpy(store.items[0].name, "Aspirin");
    store.items[0].quantity = 100;
    store.items[0].price = 0.50;

    strcpy(store.items[1].name, "Ibuprofen");
    store.items[1].quantity = 50;
    store.items[1].price = 1.00;

    strcpy(store.items[2].name, "Acetaminophen");
    store.items[2].quantity = 25;
    store.items[2].price = 0.75;

    return store;
}

// Add an item to the medical store
void addItem(Store *store, char *name, int quantity, float price) {
    if (store->numItems < 100) {
        strcpy(store->items[store->numItems].name, name);
        store->items[store->numItems].quantity = quantity;
        store->items[store->numItems].price = price;
        store->numItems++;
    } else {
        printf("Error: The medical store is full.\n");
    }
}

// Remove an item from the medical store
void removeItem(Store *store, char *name) {
    int i;
    for (i = 0; i < store->numItems; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            for (int j = i + 1; j < store->numItems; j++) {
                store->items[j - 1] = store->items[j];
            }
            store->numItems--;
            return;
        }
    }
    printf("Error: The item was not found in the medical store.\n");
}

// Update the quantity of an item in the medical store
void updateQuantity(Store *store, char *name, int quantity) {
    int i;
    for (i = 0; i < store->numItems; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            store->items[i].quantity = quantity;
            return;
        }
    }
    printf("Error: The item was not found in the medical store.\n");
}

// Print the contents of the medical store
void printStore(Store store) {
    int i;
    printf("Medical Store Contents:\n");
    for (i = 0; i < store.numItems; i++) {
        printf("%s (%d, %.2f)\n", store.items[i].name, store.items[i].quantity, store.items[i].price);
    }
}

// Main function
int main() {
    Store store = initStore();

    // Add some items to the store
    addItem(&store, "Paracetamol", 20, 0.75);
    addItem(&store, "Ibuprofen", 15, 1.00);

    // Remove an item from the store
    removeItem(&store, "Ibuprofen");

    // Update the quantity of an item in the store
    updateQuantity(&store, "Aspirin", 120);

    // Print the contents of the store
    printStore(store);

    return 0;
}