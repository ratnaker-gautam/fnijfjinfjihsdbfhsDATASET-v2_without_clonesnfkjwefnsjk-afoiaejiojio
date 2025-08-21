//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define constants
#define MAX_PRODUCTS 100
#define MAX_STOCK 10000

// Define data types
typedef struct {
    char name[50];
    int quantity;
    double price;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Warehouse;

// Function prototypes
void initialize_warehouse(Warehouse* warehouse);
void print_warehouse(Warehouse warehouse);
void add_product(Warehouse* warehouse, Product product);
void remove_product(Warehouse* warehouse, char* product_name);
void update_quantity(Warehouse* warehouse, char* product_name, int quantity);

// Main function
int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    // Add products to warehouse
    add_product(&warehouse, (Product){"Apples", 100, 1.5});
    add_product(&warehouse, (Product){"Bananas", 200, 2.5});
    add_product(&warehouse, (Product){"Oranges", 300, 3.5});

    // Print warehouse
    print_warehouse(warehouse);

    // Remove product
    remove_product(&warehouse, "Bananas");

    // Update quantity
    update_quantity(&warehouse, "Apples", 20);

    // Print warehouse again
    print_warehouse(warehouse);

    return 0;
}

// Function definitions
void initialize_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

void print_warehouse(Warehouse warehouse) {
    for (int i = 0; i < warehouse.num_products; i++) {
        printf("%s: %d x %.2f\n", warehouse.products[i].name, warehouse.products[i].quantity, warehouse.products[i].price);
    }
}

void add_product(Warehouse* warehouse, Product product) {
    warehouse->products[warehouse->num_products] = product;
    warehouse->num_products++;
}

void remove_product(Warehouse* warehouse, char* product_name) {
    int index = -1;
    for (int i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, product_name) == 0) {
            index = i;
            break;
        }
    }

    if (index >= 0) {
        for (int i = index; i < warehouse->num_products - 1; i++) {
            warehouse->products[i] = warehouse->products[i + 1];
        }
        warehouse->num_products--;
    }
}

void update_quantity(Warehouse* warehouse, char* product_name, int quantity) {
    int index = -1;
    for (int i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, product_name) == 0) {
            index = i;
            break;
        }
    }

    if (index >= 0) {
        warehouse->products[index].quantity = quantity;
    }
}