//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_SIZE 50

// Define the structure for each product in the warehouse
typedef struct {
    char name[MAX_PRODUCT_SIZE];
    int quantity;
    float price;
} Product;

// Define the structure for each warehouse
typedef struct {
    char name[MAX_WAREHOUSE_SIZE];
    Product products[MAX_PRODUCT_SIZE];
    int num_products;
} Warehouse;

// Function to add a new product to the warehouse
void addProduct(Warehouse* warehouse, char* name, int quantity, float price) {
    if(warehouse->num_products >= MAX_PRODUCT_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->products[warehouse->num_products].name, name);
    warehouse->products[warehouse->num_products].quantity = quantity;
    warehouse->products[warehouse->num_products].price = price;
    warehouse->num_products++;
}

// Function to remove a product from the warehouse
void removeProduct(Warehouse* warehouse, int index) {
    if(index >= warehouse->num_products) {
        printf("Invalid product index.\n");
        return;
    }
    warehouse->num_products--;
    for(int i=index; i<warehouse->num_products; i++) {
        strcpy(warehouse->products[i].name, warehouse->products[i+1].name);
        warehouse->products[i].quantity = warehouse->products[i+1].quantity;
        warehouse->products[i].price = warehouse->products[i+1].price;
    }
}

// Function to print the contents of the warehouse
void printWarehouse(Warehouse* warehouse) {
    printf("Warehouse Name: %s\n", warehouse->name);
    printf("Number of Products: %d\n", warehouse->num_products);
    for(int i=0; i<warehouse->num_products; i++) {
        printf("Product %d:\n", i+1);
        printf("Name: %s\n", warehouse->products[i].name);
        printf("Quantity: %d\n", warehouse->products[i].quantity);
        printf("Price: $%.2f\n\n", warehouse->products[i].price);
    }
}

// Main function to test the warehouse management system
int main() {
    Warehouse myWarehouse;
    strcpy(myWarehouse.name, "My Warehouse");
    addProduct(&myWarehouse, "Apples", 100, 0.50);
    addProduct(&myWarehouse, "Oranges", 50, 0.75);
    printWarehouse(&myWarehouse);
    removeProduct(&myWarehouse, 0);
    printWarehouse(&myWarehouse);
    return 0;
}