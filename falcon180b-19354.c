//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000

// structure for a product in the warehouse
typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

// structure for the warehouse
typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int size;
} Warehouse;

// function to initialize the warehouse
void initWarehouse(Warehouse* warehouse) {
    warehouse->size = 0;
}

// function to add a product to the warehouse
void addProduct(Warehouse* warehouse, char* name, int quantity) {
    if (warehouse->size >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }

    strcpy(warehouse->products[warehouse->size].name, name);
    warehouse->products[warehouse->size].quantity = quantity;
    warehouse->size++;
}

// function to remove a product from the warehouse
void removeProduct(Warehouse* warehouse, char* name) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->size--;
            break;
        }
    }
}

// function to update the quantity of a product in the warehouse
void updateProductQuantity(Warehouse* warehouse, char* name, int quantity) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;
            break;
        }
    }
}

// function to display the contents of the warehouse
void displayWarehouse(Warehouse* warehouse) {
    int i;

    printf("Warehouse Contents:\n");
    for (i = 0; i < warehouse->size; i++) {
        printf("%s - %d units\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addProduct(&warehouse, "Apples", 100);
    addProduct(&warehouse, "Oranges", 200);
    addProduct(&warehouse, "Bananas", 300);

    displayWarehouse(&warehouse);

    removeProduct(&warehouse, "Bananas");

    displayWarehouse(&warehouse);

    updateProductQuantity(&warehouse, "Apples", 50);

    displayWarehouse(&warehouse);

    return 0;
}