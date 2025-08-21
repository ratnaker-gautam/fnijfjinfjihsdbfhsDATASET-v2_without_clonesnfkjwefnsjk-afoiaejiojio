//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 100

// Define structures for warehouse and products
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

// Function prototypes
void createWarehouse(Warehouse* warehouse);
void addProduct(Warehouse* warehouse, Product product);
void removeProduct(Warehouse* warehouse, char* productName);
void updateProductQuantity(Warehouse* warehouse, char* productName, int newQuantity);
void printProducts(Warehouse* warehouse);

// Main function
int main() {
    Warehouse myWarehouse;
    createWarehouse(&myWarehouse);

    // Example usage
    addProduct(&myWarehouse, (Product) {"Apple", 100, 0.5});
    addProduct(&myWarehouse, (Product) {"Banana", 200, 0.3});
    printProducts(&myWarehouse);

    removeProduct(&myWarehouse, "Apple");
    printProducts(&myWarehouse);

    updateProductQuantity(&myWarehouse, "Banana", 150);
    printProducts(&myWarehouse);

    return 0;
}

// Function implementations
void createWarehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

void addProduct(Warehouse* warehouse, Product product) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    strcpy(warehouse->products[warehouse->num_products].name, product.name);
    warehouse->products[warehouse->num_products].quantity = product.quantity;
    warehouse->products[warehouse->num_products].price = product.price;

    warehouse->num_products++;
}

void removeProduct(Warehouse* warehouse, char* productName) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            warehouse->num_products--;

            if (i < warehouse->num_products) {
                memmove(&warehouse->products[i], &warehouse->products[i+1], sizeof(Product) * (warehouse->num_products - i));
            }

            return;
        }
    }

    printf("Error: Product not found.\n");
}

void updateProductQuantity(Warehouse* warehouse, char* productName, int newQuantity) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            warehouse->products[i].quantity = newQuantity;
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void printProducts(Warehouse* warehouse) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        printf("Product: %s\n", warehouse->products[i].name);
        printf("Quantity: %d\n", warehouse->products[i].quantity);
        printf("Price: $%.2f\n\n", warehouse->products[i].price);
    }
}