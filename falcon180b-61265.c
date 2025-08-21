//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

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
    Product products[100]; // Assuming a warehouse can store a maximum of 100 products
} Warehouse;

// Function to initialize a warehouse
void initializeWarehouse(Warehouse* warehouse) {
    strcpy(warehouse->name, "Default Warehouse");
    warehouse->capacity = 100;
    int i;
    for (i = 0; i < 100; i++) {
        warehouse->products[i].quantity = 0;
        strcpy(warehouse->products[i].name, "");
        warehouse->products[i].price = 0.0;
    }
}

// Function to add a product to the warehouse
void addProduct(Warehouse* warehouse, Product product) {
    int i;
    for (i = 0; i < 100; i++) {
        if (warehouse->products[i].quantity == 0) {
            strcpy(warehouse->products[i].name, product.name);
            warehouse->products[i].quantity = product.quantity;
            warehouse->products[i].price = product.price;
            return;
        }
    }
    printf("Warehouse is full. Cannot add product.\n");
}

// Function to remove a product from the warehouse
void removeProduct(Warehouse* warehouse, char* productName) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            warehouse->products[i].quantity = 0;
            strcpy(warehouse->products[i].name, "");
            warehouse->products[i].price = 0.0;
            return;
        }
    }
    printf("Product not found in warehouse.\n");
}

// Function to update the quantity of a product in the warehouse
void updateQuantity(Warehouse* warehouse, char* productName, int newQuantity) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            warehouse->products[i].quantity = newQuantity;
            return;
        }
    }
    printf("Product not found in warehouse.\n");
}

// Function to display the details of a product in the warehouse
void displayProductDetails(Product product) {
    printf("Product Name: %s\n", product.name);
    printf("Quantity: %d\n", product.quantity);
    printf("Price: $%.2f\n", product.price);
}

// Function to display the contents of the warehouse
void displayWarehouseContents(Warehouse warehouse) {
    int i;
    printf("Warehouse Name: %s\n", warehouse.name);
    printf("Capacity: %d\n", warehouse.capacity);
    printf("Products:\n");
    for (i = 0; i < 100; i++) {
        if (warehouse.products[i].quantity > 0) {
            displayProductDetails(warehouse.products[i]);
        }
    }
}

int main() {
    Warehouse myWarehouse;
    initializeWarehouse(&myWarehouse);

    addProduct(&myWarehouse, (Product){"Apples", 10, 1.50});
    addProduct(&myWarehouse, (Product){"Oranges", 5, 1.00});

    displayWarehouseContents(myWarehouse);

    removeProduct(&myWarehouse, "Oranges");

    displayWarehouseContents(myWarehouse);

    updateQuantity(&myWarehouse, "Apples", 20);

    displayWarehouseContents(myWarehouse);

    return 0;
}