//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: ultraprecise
/*
 * Medical Store Management System
 *
 * Author: [Your Name]
 * Date: [Date]
 *
 * This program is an example of a simple medical store management system. It allows users to
 * add, remove, and display products in the store. It also allows users to generate a
 * report of the store's inventory.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

// Product structure
typedef struct {
    char name[30];
    float price;
    int quantity;
} Product;

// Store structure
typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Store;

// Function prototypes
void add_product(Store *store, char *name, float price, int quantity);
void remove_product(Store *store, char *name);
void display_store(Store *store);
void generate_report(Store *store);

int main() {
    Store store;
    store.num_products = 0;

    // Add some products to the store
    add_product(&store, "Pain Reliever", 15.99, 10);
    add_product(&store, "Band-Aid", 5.99, 20);
    add_product(&store, "Antibiotic Ointment", 29.99, 5);

    // Remove a product from the store
    remove_product(&store, "Band-Aid");

    // Display the store
    display_store(&store);

    // Generate a report of the store's inventory
    generate_report(&store);

    return 0;
}

void add_product(Store *store, char *name, float price, int quantity) {
    // Make sure there is space in the store
    if (store->num_products == MAX_PRODUCTS) {
        printf("Store is full, cannot add more products\n");
        return;
    }

    // Add the product to the store
    strcpy(store->products[store->num_products].name, name);
    store->products[store->num_products].price = price;
    store->products[store->num_products].quantity = quantity;
    store->num_products++;
}

void remove_product(Store *store, char *name) {
    // Find the product in the store
    int i;
    for (i = 0; i < store->num_products; i++) {
        if (strcmp(store->products[i].name, name) == 0) {
            break;
        }
    }

    // If the product was found, remove it from the store
    if (i < store->num_products) {
        // Shift the remaining products to the left
        for (int j = i; j < store->num_products - 1; j++) {
            store->products[j] = store->products[j + 1];
        }

        // Decrement the number of products in the store
        store->num_products--;
    } else {
        printf("Product '%s' not found in the store\n", name);
    }
}

void display_store(Store *store) {
    // Display the store's products
    for (int i = 0; i < store->num_products; i++) {
        printf("%s: $%.2f (%d left)\n", store->products[i].name, store->products[i].price, store->products[i].quantity);
    }
}

void generate_report(Store *store) {
    // Calculate the total value of the store
    float total_value = 0;
    for (int i = 0; i < store->num_products; i++) {
        total_value += store->products[i].price * store->products[i].quantity;
    }

    // Calculate the average price of the store
    float average_price = total_value / store->num_products;

    // Display the report
    printf("Store Report\n");
    printf("Total Value: $%.2f\n", total_value);
    printf("Average Price: $%.2f\n", average_price);
}