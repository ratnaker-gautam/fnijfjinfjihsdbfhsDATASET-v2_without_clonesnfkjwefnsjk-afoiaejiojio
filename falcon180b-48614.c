//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define the structure of a warehouse
typedef struct {
    char name[50];
    int capacity;
    int current_quantity;
    Product products[100];
} Warehouse;

// Function to add a product to a warehouse
void addProduct(Warehouse *warehouse, Product product) {
    int i = 0;
    while (i < warehouse->current_quantity && strcmp(warehouse->products[i].name, product.name)!= 0) {
        i++;
    }
    if (i == warehouse->current_quantity) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->products[i].name, product.name);
    warehouse->products[i].quantity = product.quantity;
    warehouse->products[i].price = product.price;
    warehouse->current_quantity++;
}

// Function to remove a product from a warehouse
void removeProduct(Warehouse *warehouse, char *name) {
    int i = 0;
    while (i < warehouse->current_quantity && strcmp(warehouse->products[i].name, name)!= 0) {
        i++;
    }
    if (i == warehouse->current_quantity) {
        printf("Product not found.\n");
        return;
    }
    warehouse->current_quantity--;
    for (int j = i; j < warehouse->current_quantity; j++) {
        strcpy(warehouse->products[j].name, warehouse->products[j + 1].name);
        warehouse->products[j].quantity = warehouse->products[j + 1].quantity;
        warehouse->products[j].price = warehouse->products[j + 1].price;
    }
}

// Function to print the products in a warehouse
void printProducts(Warehouse *warehouse) {
    printf("Name\tQuantity\tPrice\n");
    for (int i = 0; i < warehouse->current_quantity; i++) {
        printf("%s\t%d\t%.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

// Main function
int main() {
    Warehouse myWarehouse = {"My Warehouse", 1000, 0};
    Product myProduct = {"Apple", 100, 1.00};
    addProduct(&myWarehouse, myProduct);
    printProducts(&myWarehouse);
    removeProduct(&myWarehouse, "Apple");
    printProducts(&myWarehouse);
    return 0;
}