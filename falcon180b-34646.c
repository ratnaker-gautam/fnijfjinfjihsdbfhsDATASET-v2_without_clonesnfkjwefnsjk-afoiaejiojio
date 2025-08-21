//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_SIZE 20

typedef struct {
    char name[MAX_PRODUCT_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int number_of_products;
} Warehouse;

void initialize_warehouse(Warehouse* warehouse) {
    warehouse->number_of_products = 0;
}

void add_product(Warehouse* warehouse, const char* name, int quantity, float price) {
    if (warehouse->number_of_products == MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;
    product.price = price;

    warehouse->products[warehouse->number_of_products++] = product;
}

void remove_product(Warehouse* warehouse, const char* name) {
    int i;

    for (i = 0; i < warehouse->number_of_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->number_of_products--;

            for (int j = i; j < warehouse->number_of_products; j++) {
                warehouse->products[j] = warehouse->products[j + 1];
            }

            break;
        }
    }
}

void display_warehouse(Warehouse* warehouse) {
    printf("Warehouse:\n");

    for (int i = 0; i < warehouse->number_of_products; i++) {
        printf("Product %d:\n", i + 1);
        printf("  Name: %s\n", warehouse->products[i].name);
        printf("  Quantity: %d\n", warehouse->products[i].quantity);
        printf("  Price: $%.2f\n", warehouse->products[i].price);
        printf("\n");
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_product(&warehouse, "Apple", 100, 0.50);
    add_product(&warehouse, "Banana", 50, 0.25);
    add_product(&warehouse, "Orange", 200, 0.75);

    display_warehouse(&warehouse);

    remove_product(&warehouse, "Banana");

    display_warehouse(&warehouse);

    return 0;
}