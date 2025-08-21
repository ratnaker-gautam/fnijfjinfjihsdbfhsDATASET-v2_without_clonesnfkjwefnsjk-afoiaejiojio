//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char product_name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

void init_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

void add_product(Warehouse* warehouse, char* product_name, int quantity) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->products[warehouse->num_products].product_name, product_name);
    warehouse->products[warehouse->num_products].quantity = quantity;
    warehouse->num_products++;
}

void remove_product(Warehouse* warehouse, char* product_name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].product_name, product_name) == 0) {
            warehouse->num_products--;
            if (i < warehouse->num_products) {
                memmove(&warehouse->products[i], &warehouse->products[i+1], sizeof(Product) * (warehouse->num_products - i));
            }
            break;
        }
    }
}

void print_warehouse(Warehouse* warehouse) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%s: %d\n", warehouse->products[i].product_name, warehouse->products[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);
    add_product(&warehouse, "Apples", 500);
    add_product(&warehouse, "Oranges", 300);
    print_warehouse(&warehouse);
    remove_product(&warehouse, "Apples");
    print_warehouse(&warehouse);
    return 0;
}