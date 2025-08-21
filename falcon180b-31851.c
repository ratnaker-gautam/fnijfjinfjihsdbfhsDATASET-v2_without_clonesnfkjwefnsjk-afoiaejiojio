//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_CAPACITY 10000 // maximum capacity of the warehouse
#define MAX_PRODUCT_NAME_LENGTH 100 // maximum length of a product name
#define MAX_PRODUCT_QUANTITY 1000 // maximum quantity of a product that can be stored in the warehouse

// structure to represent a product
typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH]; // name of the product
    int quantity; // quantity of the product in the warehouse
} Product;

// structure to represent a warehouse
typedef struct {
    Product products[MAX_WAREHOUSE_CAPACITY]; // array of products in the warehouse
    int num_products; // number of products in the warehouse
} Warehouse;

// function to initialize a warehouse
void init_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

// function to add a product to the warehouse
void add_product(Warehouse* warehouse, const char* name, int quantity) {
    if (warehouse->num_products >= MAX_WAREHOUSE_CAPACITY) {
        printf("Error: warehouse is full.\n");
        return;
    }

    Product* product = &warehouse->products[warehouse->num_products];
    strncpy(product->name, name, MAX_PRODUCT_NAME_LENGTH);
    product->quantity = quantity;
    warehouse->num_products++;
}

// function to remove a product from the warehouse
void remove_product(Warehouse* warehouse, const char* name) {
    for (int i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            memmove(&warehouse->products[i], &warehouse->products[i + 1], sizeof(Product) * (warehouse->num_products - i - 1));
            warehouse->num_products--;
            return;
        }
    }

    printf("Error: product not found.\n");
}

// function to print the contents of the warehouse
void print_warehouse(Warehouse* warehouse) {
    printf("Warehouse contents:\n");
    for (int i = 0; i < warehouse->num_products; i++) {
        printf("%s: %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

// main function
int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, "Apples", 500);
    add_product(&warehouse, "Oranges", 300);
    add_product(&warehouse, "Bananas", 200);

    print_warehouse(&warehouse);

    remove_product(&warehouse, "Apples");

    print_warehouse(&warehouse);

    return 0;
}