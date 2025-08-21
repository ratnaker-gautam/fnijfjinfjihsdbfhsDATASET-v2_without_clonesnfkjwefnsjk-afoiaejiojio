//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products and warehouses
#define MAX_PRODUCTS 100
#define MAX_WAREHOUSES 10

// Define the product and warehouse structures
typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    int id;
    char name[50];
    int capacity;
    Product products[MAX_PRODUCTS];
} Warehouse;

// Define the warehouse management system functions
void addProduct(Warehouse *warehouse, Product product);
Product getProductById(Warehouse *warehouse, int id);
void updateProduct(Warehouse *warehouse, Product product);
void deleteProduct(Warehouse *warehouse, int id);
void addWarehouse(Warehouse warehouses[], Warehouse warehouse);
Warehouse getWarehouseById(Warehouse warehouses[], int id);
void updateWarehouse(Warehouse warehouses[], Warehouse warehouse);
void deleteWarehouse(Warehouse warehouses[], int id);
void printProducts(Warehouse *warehouse);
void printWarehouses(Warehouse warehouses[]);

// Main function
int main() {
    // Create an array of warehouses
    Warehouse warehouses[MAX_WAREHOUSES];

    // Initialize the warehouses
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        warehouses[i].id = 0;
        strcpy(warehouses[i].name, "");
        warehouses[i].capacity = 0;
        for (int j = 0; j < MAX_PRODUCTS; j++) {
            warehouses[i].products[j] = (Product){0, "", 0, 0.0};
        }
    }

    // Add a warehouse
    Warehouse warehouse1 = {1, "Warehouse 1", 100};
    addWarehouse(warehouses, warehouse1);

    // Add some products to the warehouse
    Product product1 = {1, "Product 1", 10, 10.0};
    addProduct(&warehouse1, product1);
    Product product2 = {2, "Product 2", 20, 20.0};
    addProduct(&warehouse1, product2);

    // Print the products in the warehouse
    printProducts(&warehouse1);

    // Get a product by its ID
    Product product3 = getProductById(&warehouse1, 1);
    printf("Product 1: %s, Quantity: %d, Price: %.2f\n", product3.name, product3.quantity, product3.price);

    // Update a product
    product3.quantity = 30;
    updateProduct(&warehouse1, product3);

    // Delete a product
    deleteProduct(&warehouse1, 2);

    // Print the products in the warehouse again
    printProducts(&warehouse1);

    // Add another warehouse
    Warehouse warehouse2 = {2, "Warehouse 2", 150};
    addWarehouse(warehouses, warehouse2);

    // Update the second warehouse
    warehouse2.capacity = 200;
    updateWarehouse(warehouses, warehouse2);

    // Delete the first warehouse
    deleteWarehouse(warehouses, 1);

    // Print the warehouses
    printWarehouses(warehouses);

    return 0;
}

// Function to add a product to a warehouse
void addProduct(Warehouse *warehouse, Product product) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse->products[i].id == 0) {
            warehouse->products[i] = product;
            break;
        }
    }
}

// Function to get a product by its ID
Product getProductById(Warehouse *warehouse, int id) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse->products[i].id == id) {
            return warehouse->products[i];
        }
    }

    // Return an empty product if the product is not found
    return (Product){0, "", 0, 0.0};
}

// Function to update a product
void updateProduct(Warehouse *warehouse, Product product) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse->products[i].id == product.id) {
            warehouse->products[i] = product;
            break;
        }
    }
}

// Function to delete a product
void deleteProduct(Warehouse *warehouse, int id) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse->products[i].id == id) {
            warehouse->products[i] = (Product){0, "", 0, 0.0};
            break;
        }
    }
}

// Function to add a warehouse
void addWarehouse(Warehouse warehouses[], Warehouse warehouse) {
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (warehouses[i].id == 0) {
            warehouses[i] = warehouse;
            break;
        }
    }
}

// Function to get a warehouse by its ID
Warehouse getWarehouseById(Warehouse warehouses[], int id) {
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (warehouses[i].id == id) {
            return warehouses[i];
        }
    }

    // Return an empty warehouse if the warehouse is not found
    return (Warehouse){0, "", 0, {0}};
}

// Function to update a warehouse
void updateWarehouse(Warehouse warehouses[], Warehouse warehouse) {
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (warehouses[i].id == warehouse.id) {
            warehouses[i] = warehouse;
            break;
        }
    }
}

// Function to delete a warehouse
void deleteWarehouse(Warehouse warehouses[], int id) {
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (warehouses[i].id == id) {
            warehouses[i] = (Warehouse){0, "", 0, {0}};
            break;
        }
    }
}

// Function to print the products in a warehouse
void printProducts(Warehouse *warehouse) {
    printf("Products in Warehouse %d:\n", warehouse->id);
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse->products[i].id != 0) {
            printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", warehouse->products[i].id, warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
        }
    }
}

// Function to print the warehouses
void printWarehouses(Warehouse warehouses[]) {
    printf("Warehouses:\n");
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (warehouses[i].id != 0) {
            printf("ID: %d, Name: %s, Capacity: %d\n", warehouses[i].id, warehouses[i].name, warehouses[i].capacity);
        }
    }
}