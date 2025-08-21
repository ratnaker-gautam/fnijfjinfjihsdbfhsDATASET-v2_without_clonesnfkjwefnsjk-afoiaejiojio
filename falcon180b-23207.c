//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_SIZE 50
#define MAX_PRODUCT_QUANTITY 100

typedef struct product {
    char name[MAX_PRODUCT_NAME_SIZE];
    int quantity;
} Product;

typedef struct warehouse {
    Product products[MAX_WAREHOUSE_SIZE];
    int size;
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
    warehouse->size = 0;
}

void add_product(Warehouse *warehouse, char *name, int quantity) {
    if (warehouse->size >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }

    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity += quantity;
            return;
        }
    }

    strcpy(warehouse->products[warehouse->size].name, name);
    warehouse->products[warehouse->size].quantity = quantity;
    warehouse->size++;
}

void remove_product(Warehouse *warehouse, char *name, int quantity) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            if (warehouse->products[i].quantity >= quantity) {
                warehouse->products[i].quantity -= quantity;
            } else {
                printf("Not enough quantity of product '%s'!\n", name);
            }
            return;
        }
    }

    printf("Product '%s' not found!\n", name);
}

void display_warehouse(Warehouse *warehouse) {
    printf("Warehouse:\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("Product name: %s\nQuantity: %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, "Apple", 100);
    add_product(&warehouse, "Banana", 200);
    add_product(&warehouse, "Orange", 300);

    display_warehouse(&warehouse);

    remove_product(&warehouse, "Apple", 50);

    display_warehouse(&warehouse);

    return 0;
}