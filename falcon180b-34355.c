//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_NAME_LENGTH 50

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

void initialize_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

int add_product(Warehouse* warehouse, const char* name, int quantity, float price) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return -1;
    }

    Product product;
    strncpy(product.name, name, MAX_PRODUCT_NAME_LENGTH);
    product.quantity = quantity;
    product.price = price;

    warehouse->products[warehouse->num_products++] = product;

    printf("Product added successfully.\n");
    return 0;
}

int remove_product(Warehouse* warehouse, const char* name) {
    for (int i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            printf("Product removed successfully.\n");
            for (int j = i; j < warehouse->num_products - 1; j++) {
                warehouse->products[j] = warehouse->products[j + 1];
            }
            warehouse->num_products--;
            return 0;
        }
    }

    printf("Product not found.\n");
    return -1;
}

int update_product_quantity(Warehouse* warehouse, const char* name, int quantity) {
    for (int i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;
            printf("Product quantity updated successfully.\n");
            return 0;
        }
    }

    printf("Product not found.\n");
    return -1;
}

void display_warehouse(Warehouse* warehouse) {
    printf("Warehouse Contents:\n");
    for (int i = 0; i < warehouse->num_products; i++) {
        printf("%s - Quantity: %d - Price: %.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_product(&warehouse, "Apple", 100, 0.50);
    add_product(&warehouse, "Banana", 50, 0.25);
    add_product(&warehouse, "Orange", 25, 0.75);

    display_warehouse(&warehouse);

    remove_product(&warehouse, "Banana");

    display_warehouse(&warehouse);

    update_product_quantity(&warehouse, "Apple", 75);

    display_warehouse(&warehouse);

    return 0;
}