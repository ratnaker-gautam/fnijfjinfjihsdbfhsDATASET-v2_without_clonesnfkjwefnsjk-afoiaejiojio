//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum number of products and warehouses
#define MAX_PRODUCTS 100
#define MAX_WAREHOUSES 10

// Define structure for product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define structure for warehouse
typedef struct {
    char name[50];
    Product products[MAX_PRODUCTS];
    int num_products;
} Warehouse;

// Function to add product to warehouse
void addProduct(Warehouse* warehouse, Product product) {
    if (warehouse->num_products == MAX_PRODUCTS) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->products[warehouse->num_products].name, product.name);
    warehouse->products[warehouse->num_products].quantity = product.quantity;
    warehouse->products[warehouse->num_products].price = product.price;
    warehouse->num_products++;
}

// Function to remove product from warehouse
void removeProduct(Warehouse* warehouse, char* productName) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            warehouse->num_products--;
            while (i < warehouse->num_products) {
                strcpy(warehouse->products[i].name, warehouse->products[i+1].name);
                warehouse->products[i].quantity = warehouse->products[i+1].quantity;
                warehouse->products[i].price = warehouse->products[i+1].price;
                i++;
            }
            return;
        }
    }
    printf("Product not found.\n");
}

// Function to display products in warehouse
void displayProducts(Warehouse* warehouse) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%s - Quantity: %d - Price: $%.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

// Function to initialize warehouse
void initWarehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

int main() {
    Warehouse warehouse1;
    initWarehouse(&warehouse1);

    addProduct(&warehouse1, (Product){"Apple", 100, 0.50});
    addProduct(&warehouse1, (Product){"Banana", 200, 0.25});
    addProduct(&warehouse1, (Product){"Orange", 50, 0.75});

    displayProducts(&warehouse1);

    removeProduct(&warehouse1, "Banana");

    displayProducts(&warehouse1);

    return 0;
}