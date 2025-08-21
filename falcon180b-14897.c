//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000
#define MAX_PRICE 100000

// Product structure
typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Product;

// Warehouse structure
typedef struct {
    Product products[MAX_SIZE];
    int size;
} Warehouse;

// Function to add a product to the warehouse
void add_product(Warehouse* warehouse, Product* product) {
    if (warehouse->size >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, product->name) == 0) {
            printf("Product already exists in the warehouse.\n");
            return;
        }
    }
    strcpy(warehouse->products[warehouse->size].name, product->name);
    warehouse->products[warehouse->size].quantity = product->quantity;
    warehouse->products[warehouse->size].price = product->price;
    warehouse->size++;
    printf("Product added to the warehouse.\n");
}

// Function to remove a product from the warehouse
void remove_product(Warehouse* warehouse, char* name) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            for (int j = i; j < warehouse->size - 1; j++) {
                strcpy(warehouse->products[j].name, warehouse->products[j+1].name);
                warehouse->products[j].quantity = warehouse->products[j+1].quantity;
                warehouse->products[j].price = warehouse->products[j+1].price;
            }
            warehouse->size--;
            printf("Product removed from the warehouse.\n");
            return;
        }
    }
    printf("Product not found in the warehouse.\n");
}

// Function to update the quantity of a product in the warehouse
void update_quantity(Warehouse* warehouse, char* name, int quantity) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;
            printf("Quantity updated for product '%s'.\n", name);
            return;
        }
    }
    printf("Product not found in the warehouse.\n");
}

// Function to update the price of a product in the warehouse
void update_price(Warehouse* warehouse, char* name, float price) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].price = price;
            printf("Price updated for product '%s'.\n", name);
            return;
        }
    }
    printf("Product not found in the warehouse.\n");
}

// Function to display all products in the warehouse
void display_products(Warehouse* warehouse) {
    printf("Products in the warehouse:\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: %.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    warehouse.size = 0;

    // Add some products to the warehouse
    Product product1 = {"Product 1", 50, 10.00};
    Product product2 = {"Product 2", 100, 20.00};
    add_product(&warehouse, &product1);
    add_product(&warehouse, &product2);

    // Display all products in the warehouse
    display_products(&warehouse);

    // Remove a product from the warehouse
    remove_product(&warehouse, "Product 1");

    // Display all products in the warehouse
    display_products(&warehouse);

    // Update the quantity of a product in the warehouse
    update_quantity(&warehouse, "Product 2", 75);

    // Display all products in the warehouse
    display_products(&warehouse);

    // Update the price of a product in the warehouse
    update_price(&warehouse, "Product 2", 25.00);

    // Display all products in the warehouse
    display_products(&warehouse);

    return 0;
}