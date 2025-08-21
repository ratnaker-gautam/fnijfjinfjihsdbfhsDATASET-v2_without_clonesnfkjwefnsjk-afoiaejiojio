//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000

// Define the structure of a product
typedef struct product {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

// Define the structure of a warehouse
typedef struct warehouse {
    Product products[MAX_WAREHOUSE_SIZE];
    int size;
} Warehouse;

// Function to initialize a warehouse with a given size
void init_warehouse(Warehouse* w, int size) {
    w->size = size;
    for (int i = 0; i < size; i++) {
        w->products[i].quantity = 0;
        strcpy(w->products[i].name, "");
    }
}

// Function to add a product to a warehouse
void add_product(Warehouse* w, char* name, int quantity) {
    for (int i = 0; i < w->size; i++) {
        if (w->products[i].quantity == 0) {
            strcpy(w->products[i].name, name);
            w->products[i].quantity = quantity;
            return;
        }
    }
    printf("Warehouse is full.\n");
}

// Function to remove a product from a warehouse
void remove_product(Warehouse* w, char* name) {
    for (int i = 0; i < w->size; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->products[i].quantity = 0;
            strcpy(w->products[i].name, "");
            return;
        }
    }
    printf("Product not found.\n");
}

// Function to display the contents of a warehouse
void display_warehouse(Warehouse* w) {
    printf("Warehouse Contents:\n");
    for (int i = 0; i < w->size; i++) {
        if (w->products[i].quantity > 0) {
            printf("%s - %d units\n", w->products[i].name, w->products[i].quantity);
        }
    }
}

int main() {
    // Initialize a warehouse with a size of 5
    Warehouse w;
    init_warehouse(&w, 5);

    // Add some products to the warehouse
    add_product(&w, "Apples", 100);
    add_product(&w, "Oranges", 50);
    add_product(&w, "Bananas", 200);

    // Display the contents of the warehouse
    display_warehouse(&w);

    // Remove a product from the warehouse
    remove_product(&w, "Oranges");

    // Display the updated contents of the warehouse
    display_warehouse(&w);

    return 0;
}