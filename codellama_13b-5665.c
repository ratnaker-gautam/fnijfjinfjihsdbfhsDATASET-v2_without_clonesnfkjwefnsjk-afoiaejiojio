//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a product
typedef struct {
    char name[20];
    int price;
    int quantity;
} Product;

// Structure to represent a warehouse
typedef struct {
    int capacity;
    int current_stock;
    Product products[10];
} Warehouse;

// Function to add a product to the warehouse
void add_product(Warehouse* warehouse, Product product) {
    if (warehouse->current_stock < warehouse->capacity) {
        warehouse->products[warehouse->current_stock] = product;
        warehouse->current_stock++;
    }
}

// Function to remove a product from the warehouse
void remove_product(Warehouse* warehouse, Product product) {
    for (int i = 0; i < warehouse->current_stock; i++) {
        if (strcmp(warehouse->products[i].name, product.name) == 0) {
            warehouse->products[i] = warehouse->products[warehouse->current_stock - 1];
            warehouse->current_stock--;
            break;
        }
    }
}

// Function to check if a product is in the warehouse
int is_product_in_warehouse(Warehouse* warehouse, Product product) {
    for (int i = 0; i < warehouse->current_stock; i++) {
        if (strcmp(warehouse->products[i].name, product.name) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to display the warehouse inventory
void display_warehouse_inventory(Warehouse* warehouse) {
    printf("Warehouse Inventory:\n");
    for (int i = 0; i < warehouse->current_stock; i++) {
        printf("%s - %d\n", warehouse->products[i].name, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    warehouse.capacity = 100;
    warehouse.current_stock = 0;

    Product product1;
    strcpy(product1.name, "Apple");
    product1.price = 50;
    product1.quantity = 10;

    Product product2;
    strcpy(product2.name, "Orange");
    product2.price = 60;
    product2.quantity = 15;

    // Add products to the warehouse
    add_product(&warehouse, product1);
    add_product(&warehouse, product2);

    // Remove a product from the warehouse
    Product product3;
    strcpy(product3.name, "Apple");
    remove_product(&warehouse, product3);

    // Check if a product is in the warehouse
    Product product4;
    strcpy(product4.name, "Banana");
    if (is_product_in_warehouse(&warehouse, product4)) {
        printf("Banana is in the warehouse.\n");
    } else {
        printf("Banana is not in the warehouse.\n");
    }

    // Display the warehouse inventory
    display_warehouse_inventory(&warehouse);

    return 0;
}