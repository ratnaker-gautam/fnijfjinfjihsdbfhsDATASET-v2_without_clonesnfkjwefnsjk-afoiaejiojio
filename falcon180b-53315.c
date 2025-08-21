//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_CAPACITY 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_NUM_PRODUCTS 100

// Structure for a product
typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
    int price;
} Product;

// Structure for a warehouse
typedef struct {
    Product products[MAX_NUM_PRODUCTS];
    int num_products;
} Warehouse;

// Function to initialize a warehouse
void init_warehouse(Warehouse* w) {
    w->num_products = 0;
}

// Function to add a product to the warehouse
void add_product(Warehouse* w, char* name, int quantity, int price) {
    if (w->num_products >= MAX_NUM_PRODUCTS) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Product p = {
       .name = name,
       .quantity = quantity,
       .price = price
    };

    strncpy(w->products[w->num_products++].name, name, MAX_PRODUCT_NAME_LENGTH);
}

// Function to remove a product from the warehouse
void remove_product(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->num_products--;
            break;
        }
    }
}

// Function to print the contents of a warehouse
void print_warehouse(Warehouse* w) {
    printf("Warehouse Contents:\n");
    printf("===================\n");

    printf("Product Name\tQuantity\tPrice\n");
    for (int i = 0; i < w->num_products; i++) {
        printf("%s\t\t%d\t\t$%d\n", w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
}

// Main function
int main() {
    // Initialize a warehouse
    Warehouse w;
    init_warehouse(&w);

    // Add some products
    add_product(&w, "Apples", 100, 50);
    add_product(&w, "Oranges", 50, 30);
    add_product(&w, "Bananas", 200, 25);

    // Print the contents of the warehouse
    print_warehouse(&w);

    // Remove a product
    remove_product(&w, "Apples");

    // Print the contents of the warehouse again
    print_warehouse(&w);

    return 0;
}