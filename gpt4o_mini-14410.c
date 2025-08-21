//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int quantity;
    double price;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int count;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->count = 0;
}

int findProductIndex(Warehouse *warehouse, int productId) {
    for (int i = 0; i < warehouse->count; i++) {
        if (warehouse->products[i].id == productId) {
            return i;
        }
    }
    return -1;
}

void addProduct(Warehouse *warehouse, int id, const char *name, int quantity, double price) {
    if (warehouse->count < MAX_PRODUCTS) {
        warehouse->products[warehouse->count].id = id;
        strncpy(warehouse->products[warehouse->count].name, name, MAX_NAME_LENGTH);
        warehouse->products[warehouse->count].quantity = quantity;
        warehouse->products[warehouse->count].price = price;
        warehouse->count++;
        printf("Product '%s' added to warehouse.\n", name);
    } else {
        printf("Warehouse is full! Cannot add more products.\n");
    }
}

void removeProduct(Warehouse *warehouse, int productId) {
    int index = findProductIndex(warehouse, productId);
    if (index != -1) {
        for (int i = index; i < warehouse->count - 1; i++) {
            warehouse->products[i] = warehouse->products[i + 1];
        }
        warehouse->count--;
        printf("Product with ID %d removed from warehouse.\n", productId);
    } else {
        printf("Product with ID %d not found in warehouse.\n", productId);
    }
}

void updateProduct(Warehouse *warehouse, int productId, int quantity, double price) {
    int index = findProductIndex(warehouse, productId);
    if (index != -1) {
        warehouse->products[index].quantity = quantity;
        warehouse->products[index].price = price;
        printf("Product with ID %d updated.\n", productId);
    } else {
        printf("Product with ID %d not found in warehouse.\n", productId);
    }
}

void displayProducts(Warehouse *warehouse) {
    printf("Warehouse Products:\n");
    for (int i = 0; i < warehouse->count; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n",
               warehouse->products[i].id, warehouse->products[i].name,
               warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

double calculateTotalValue(Warehouse *warehouse) {
    double totalValue = 0.0;
    for (int i = 0; i < warehouse->count; i++) {
        totalValue += warehouse->products[i].quantity * warehouse->products[i].price;
    }
    return totalValue;
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);
    
    addProduct(&warehouse, 1, "Widget A", 50, 2.99);
    addProduct(&warehouse, 2, "Widget B", 75, 3.49);
    addProduct(&warehouse, 3, "Widget C", 100, 1.99);
    
    displayProducts(&warehouse);
    
    updateProduct(&warehouse, 1, 60, 2.79);
    
    displayProducts(&warehouse);
    
    printf("Total value of products in warehouse: $%.2f\n", calculateTotalValue(&warehouse));
    
    removeProduct(&warehouse, 2);
    displayProducts(&warehouse);
    
    printf("Total value of products in warehouse after removal: $%.2f\n", calculateTotalValue(&warehouse));
    
    return 0;
}