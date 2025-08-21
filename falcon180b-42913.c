//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_CAPACITY 1000
#define MAX_PRODUCT_NAME_LENGTH 100

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_CAPACITY];
    int num_products;
} Warehouse;

void initialize_warehouse(Warehouse *warehouse) {
    warehouse->num_products = 0;
}

void add_product(Warehouse *warehouse, Product product) {
    if (warehouse->num_products >= MAX_WAREHOUSE_CAPACITY) {
        printf("Warehouse is full. Cannot add more products.\n");
        return;
    }

    strcpy(warehouse->products[warehouse->num_products].name, product.name);
    warehouse->products[warehouse->num_products].quantity = product.quantity;
    warehouse->products[warehouse->num_products].price = product.price;

    warehouse->num_products++;
}

void remove_product(Warehouse *warehouse, char *product_name) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, product_name) == 0) {
            warehouse->num_products--;

            if (i < warehouse->num_products) {
                memmove(&warehouse->products[i], &warehouse->products[i + 1],
                        (warehouse->num_products - i) * sizeof(Product));
            }

            break;
        }
    }
}

void display_products(Warehouse *warehouse) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: %.2f\n",
               warehouse->products[i].name, warehouse->products[i].quantity,
               warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_product(&warehouse, (Product) {"Apple", 100, 0.50});
    add_product(&warehouse, (Product) {"Banana", 200, 0.25});
    add_product(&warehouse, (Product) {"Cherry", 50, 1.00});

    display_products(&warehouse);

    remove_product(&warehouse, "Banana");

    display_products(&warehouse);

    return 0;
}