//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_WAREHOUSE_SIZE 10000

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
    float total_value;
} Warehouse;

void initialize_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
    warehouse->total_value = 0;
}

int add_product(Warehouse* warehouse, Product product) {
    if (warehouse->num_products >= MAX_PRODUCTS) {
        printf("Error: Warehouse is full.\n");
        return -1;
    }

    strcpy(warehouse->products[warehouse->num_products].name, product.name);
    warehouse->products[warehouse->num_products].quantity = product.quantity;
    warehouse->products[warehouse->num_products].price = product.price;

    warehouse->num_products++;
    warehouse->total_value += product.quantity * product.price;

    return 0;
}

int remove_product(Warehouse* warehouse, char* product_name) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, product_name) == 0) {
            warehouse->num_products--;
            warehouse->total_value -= warehouse->products[i].quantity * warehouse->products[i].price;

            return 0;
        }
    }

    printf("Error: Product not found.\n");
    return -1;
}

int update_product(Warehouse* warehouse, char* product_name, int quantity) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, product_name) == 0) {
            warehouse->products[i].quantity = quantity;
            warehouse->total_value += (quantity - warehouse->products[i].quantity) * warehouse->products[i].price;

            return 0;
        }
    }

    printf("Error: Product not found.\n");
    return -1;
}

int main() {
    Warehouse warehouse;

    initialize_warehouse(&warehouse);

    add_product(&warehouse, (Product) {"Apple", 100, 1.0});
    add_product(&warehouse, (Product) {"Banana", 50, 0.5});

    printf("Total value: $%.2f\n", warehouse.total_value);

    remove_product(&warehouse, "Banana");

    printf("Total value: $%.2f\n", warehouse.total_value);

    update_product(&warehouse, "Apple", 75);

    printf("Total value: $%.2f\n", warehouse.total_value);

    return 0;
}