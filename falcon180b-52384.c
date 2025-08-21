//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 100

typedef struct {
    char name[50];
    int quantity;
    int price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

void initializeWarehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

void addProduct(Warehouse* warehouse, Product product) {
    if (warehouse->num_products == MAX_WAREHOUSE_SIZE) {
        printf("Sorry, warehouse is full!\n");
        return;
    }
    warehouse->products[warehouse->num_products++] = product;
}

void removeProduct(Warehouse* warehouse, char* productName) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            printf("Removed %d units of %s\n", warehouse->products[i].quantity, warehouse->products[i].name);
            warehouse->num_products--;
            return;
        }
    }
    printf("Product not found!\n");
}

void displayProducts(Warehouse* warehouse) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%s - %d units - $%.2f each\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addProduct(&warehouse, (Product) {"Apples", 100, 0.50});
    addProduct(&warehouse, (Product) {"Oranges", 50, 0.75});
    addProduct(&warehouse, (Product) {"Bananas", 25, 0.25});

    displayProducts(&warehouse);

    removeProduct(&warehouse, "Apples");

    displayProducts(&warehouse);

    return 0;
}