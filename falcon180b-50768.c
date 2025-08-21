//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_WAREHOUSE_NAME_LENGTH 50

typedef struct {
    char product_name[MAX_PRODUCT_NAME_LENGTH];
    int product_quantity;
    int product_price;
} Product;

typedef struct {
    char warehouse_name[MAX_WAREHOUSE_NAME_LENGTH];
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

void initialize_warehouse(Warehouse* warehouse) {
    strcpy(warehouse->warehouse_name, "Default Warehouse");
    warehouse->num_products = 0;
}

void add_product(Warehouse* warehouse, Product product) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }

    strcpy(warehouse->products[warehouse->num_products].product_name, product.product_name);
    warehouse->products[warehouse->num_products].product_quantity = product.product_quantity;
    warehouse->products[warehouse->num_products].product_price = product.product_price;

    warehouse->num_products++;
}

void display_warehouse_contents(Warehouse* warehouse) {
    printf("Warehouse Name: %s\n", warehouse->warehouse_name);
    printf("---------------------------------\n");

    for (int i = 0; i < warehouse->num_products; i++) {
        printf("Product Name: %s\n", warehouse->products[i].product_name);
        printf("Product Quantity: %d\n", warehouse->products[i].product_quantity);
        printf("Product Price: $%d\n", warehouse->products[i].product_price);
        printf("---------------------------------\n");
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_product(&warehouse, (Product) {"Apple", 100, 10});
    add_product(&warehouse, (Product) {"Banana", 50, 5});
    add_product(&warehouse, (Product) {"Orange", 200, 20});

    display_warehouse_contents(&warehouse);

    return 0;
}