//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: energetic
/*
 * Medical Store Management System
 *
 * A simple example program to manage a medical store.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a product in the store
struct product {
    char name[50];
    float price;
    int quantity;
};

// Structure to represent a customer in the store
struct customer {
    char name[50];
    char address[50];
    char phone[15];
};

// Structure to represent a purchase in the store
struct purchase {
    int product_id;
    int quantity;
    float price;
};

// Structure to represent the store
struct store {
    char name[50];
    struct product products[100];
    struct customer customers[100];
    struct purchase purchases[100];
};

// Function to add a product to the store
void addProduct(struct store *store, char *name, float price, int quantity) {
    int i;
    for (i = 0; i < 100; i++) {
        if (store->products[i].name[0] == '\0') {
            strcpy(store->products[i].name, name);
            store->products[i].price = price;
            store->products[i].quantity = quantity;
            break;
        }
    }
}

// Function to remove a product from the store
void removeProduct(struct store *store, char *name) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(store->products[i].name, name) == 0) {
            store->products[i].name[0] = '\0';
            store->products[i].price = 0.0;
            store->products[i].quantity = 0;
            break;
        }
    }
}

// Function to add a customer to the store
void addCustomer(struct store *store, char *name, char *address, char *phone) {
    int i;
    for (i = 0; i < 100; i++) {
        if (store->customers[i].name[0] == '\0') {
            strcpy(store->customers[i].name, name);
            strcpy(store->customers[i].address, address);
            strcpy(store->customers[i].phone, phone);
            break;
        }
    }
}

// Function to remove a customer from the store
void removeCustomer(struct store *store, char *name) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(store->customers[i].name, name) == 0) {
            store->customers[i].name[0] = '\0';
            store->customers[i].address[0] = '\0';
            store->customers[i].phone[0] = '\0';
            break;
        }
    }
}

// Function to add a purchase to the store
void addPurchase(struct store *store, int product_id, int quantity) {
    int i;
    for (i = 0; i < 100; i++) {
        if (store->purchases[i].product_id == product_id) {
            store->purchases[i].quantity += quantity;
            break;
        }
    }
}

// Function to remove a purchase from the store
void removePurchase(struct store *store, int product_id, int quantity) {
    int i;
    for (i = 0; i < 100; i++) {
        if (store->purchases[i].product_id == product_id) {
            store->purchases[i].quantity -= quantity;
            break;
        }
    }
}

int main() {
    struct store store;
    strcpy(store.name, "Medical Store");

    addProduct(&store, "Pain Reliever", 10.0, 100);
    addProduct(&store, "Antibiotic", 20.0, 50);
    addProduct(&store, "Vitamin Supplement", 5.0, 100);

    addCustomer(&store, "John Doe", "123 Main St", "555-555-5555");
    addCustomer(&store, "Jane Doe", "456 Elm St", "555-555-5556");

    addPurchase(&store, 0, 5);
    addPurchase(&store, 1, 10);
    addPurchase(&store, 2, 20);

    removeProduct(&store, "Pain Reliever");
    removeCustomer(&store, "Jane Doe");
    removePurchase(&store, 1, 5);

    return 0;
}