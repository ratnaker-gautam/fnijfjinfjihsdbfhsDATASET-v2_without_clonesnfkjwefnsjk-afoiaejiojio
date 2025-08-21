//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 100

// Define the structure for a product
typedef struct {
    char name[MAX_PRODUCT_SIZE];
    int quantity;
} Product;

// Define the structure for a warehouse
typedef struct {
    char name[MAX_WAREHOUSE_SIZE];
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

// Function to add a product to the warehouse
void addProduct(Warehouse* warehouse, char* name, int quantity) {
    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;
    warehouse->products[warehouse->num_products++] = product;
}

// Function to remove a product from the warehouse
void removeProduct(Warehouse* warehouse, char* name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->num_products--;
            memmove(&warehouse->products[i], &warehouse->products[i + 1],
                    sizeof(Product) * (warehouse->num_products - i));
            break;
        }
    }
}

// Function to display the contents of the warehouse
void displayWarehouse(Warehouse* warehouse) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("Product %d: %s - %d units\n", i + 1, warehouse->products[i].name,
               warehouse->products[i].quantity);
    }
}

int main() {
    Warehouse myWarehouse;
    strcpy(myWarehouse.name, "My Warehouse");
    addProduct(&myWarehouse, "Apples", 500);
    addProduct(&myWarehouse, "Oranges", 300);
    displayWarehouse(&myWarehouse);
    removeProduct(&myWarehouse, "Apples");
    displayWarehouse(&myWarehouse);
    return 0;
}