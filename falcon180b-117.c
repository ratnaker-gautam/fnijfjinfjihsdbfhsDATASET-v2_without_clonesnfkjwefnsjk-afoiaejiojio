//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be stored
#define MAX_ITEMS 100

// Define the structure for each item in the store
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

// Define the structure for the store itself
typedef struct {
    Item items[MAX_ITEMS];
    int numItems;
} Store;

// Function to initialize the store with default values
void initStore(Store* store) {
    store->numItems = 0;
}

// Function to add an item to the store
void addItem(Store* store, char* name, int quantity, float price) {
    if (store->numItems >= MAX_ITEMS) {
        printf("Error: Store is full.\n");
        return;
    }

    strcpy(store->items[store->numItems].name, name);
    store->items[store->numItems].quantity = quantity;
    store->items[store->numItems].price = price;

    store->numItems++;
}

// Function to remove an item from the store
void removeItem(Store* store, char* name) {
    int i;

    for (i = 0; i < store->numItems; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            store->numItems--;

            for (int j = i; j < store->numItems; j++) {
                strcpy(store->items[j].name, store->items[j+1].name);
                store->items[j].quantity = store->items[j+1].quantity;
                store->items[j].price = store->items[j+1].price;
            }

            break;
        }
    }
}

// Function to print the entire inventory
void printInventory(Store* store) {
    printf("Inventory:\n");

    for (int i = 0; i < store->numItems; i++) {
        printf("%s - %d in stock - $%.2f each\n", store->items[i].name, store->items[i].quantity, store->items[i].price);
    }
}

// Function to purchase an item from the store
void purchaseItem(Store* store, char* name, int quantity) {
    int i;

    for (i = 0; i < store->numItems; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            if (store->items[i].quantity < quantity) {
                printf("Error: Not enough %s in stock.\n", name);
            } else {
                store->items[i].quantity -= quantity;
                printf("%d %s purchased for $%.2f.\n", quantity, name, quantity * store->items[i].price);
            }

            break;
        }
    }
}

int main() {
    Store store;
    initStore(&store);

    addItem(&store, "Bandages", 50, 2.50);
    addItem(&store, "Antibiotics", 30, 10.00);
    addItem(&store, "Painkillers", 100, 5.00);

    printInventory(&store);

    purchaseItem(&store, "Bandages", 10);
    purchaseItem(&store, "Antibiotics", 20);

    printInventory(&store);

    return 0;
}