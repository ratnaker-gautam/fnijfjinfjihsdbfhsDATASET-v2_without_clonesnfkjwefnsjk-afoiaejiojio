//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_PRODUCT_SIZE];
    int num_products;
} Warehouse;

void init_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

void add_product(Warehouse* warehouse, Product product) {
    if (warehouse->num_products >= MAX_PRODUCT_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    warehouse->products[warehouse->num_products++] = product;
}

void remove_product(Warehouse* warehouse, int product_id) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (warehouse->products[i].id == product_id) {
            warehouse->num_products--;

            for (int j = i; j < warehouse->num_products; j++) {
                warehouse->products[j] = warehouse->products[j + 1];
            }

            return;
        }
    }

    printf("Error: Product not found.\n");
}

void print_warehouse(Warehouse* warehouse) {
    printf("Warehouse:\n");
    printf("Num Products: %d\n", warehouse->num_products);

    for (int i = 0; i < warehouse->num_products; i++) {
        printf("ID: %d\n", warehouse->products[i].id);
        printf("Name: %s\n", warehouse->products[i].name);
        printf("Quantity: %d\n", warehouse->products[i].quantity);
        printf("Price: $%.2f\n\n", warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, (Product) {1, "Product A", 100, 10.00});
    add_product(&warehouse, (Product) {2, "Product B", 200, 20.00});
    add_product(&warehouse, (Product) {3, "Product C", 300, 30.00});

    print_warehouse(&warehouse);

    remove_product(&warehouse, 1);

    print_warehouse(&warehouse);

    return 0;
}