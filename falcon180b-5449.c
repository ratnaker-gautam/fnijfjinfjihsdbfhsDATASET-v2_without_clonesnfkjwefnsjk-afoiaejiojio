//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000

// structure to represent a product
typedef struct product {
    char name[50];
    int quantity;
    float price;
} Product;

// structure to represent a warehouse
typedef struct warehouse {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

// function to initialize a warehouse
void init_warehouse(Warehouse *warehouse) {
    warehouse->num_products = 0;
}

// function to add a product to the warehouse
void add_product(Warehouse *warehouse, Product product) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->products[warehouse->num_products].name, product.name);
    warehouse->products[warehouse->num_products].quantity = product.quantity;
    warehouse->products[warehouse->num_products].price = product.price;
    warehouse->num_products++;
}

// function to remove a product from the warehouse
void remove_product(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->num_products--;
            break;
        }
    }
}

// function to search for a product in the warehouse
Product search_product(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            return warehouse->products[i];
        }
    }
    return (Product){0};
}

// function to print the contents of the warehouse
void print_warehouse(Warehouse *warehouse) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%s (%d units) - $%.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

// main function
int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    // add some products
    add_product(&warehouse, (Product){"Apples", 100, 0.50});
    add_product(&warehouse, (Product){"Oranges", 50, 0.75});
    add_product(&warehouse, (Product){"Bananas", 25, 0.25});

    // print the contents of the warehouse
    print_warehouse(&warehouse);

    // remove a product
    remove_product(&warehouse, "Apples");

    // print the contents of the warehouse again
    print_warehouse(&warehouse);

    return 0;
}