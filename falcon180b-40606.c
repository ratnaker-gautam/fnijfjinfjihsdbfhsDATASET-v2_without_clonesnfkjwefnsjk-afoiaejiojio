//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_SIZE];
    int num_products;
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
    warehouse->num_products = 0;
}

void add_product(Warehouse *warehouse, char *name, int quantity, float price) {
    if (warehouse->num_products >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->products[warehouse->num_products].name, name);
    warehouse->products[warehouse->num_products].quantity = quantity;
    warehouse->products[warehouse->num_products].price = price;
    warehouse->num_products++;
}

void remove_product(Warehouse *warehouse, int index) {
    if (index < 0 || index >= warehouse->num_products) {
        printf("Invalid product index.\n");
        return;
    }
    warehouse->num_products--;
    for (int i = index; i < warehouse->num_products; i++) {
        strcpy(warehouse->products[i].name, warehouse->products[i+1].name);
        warehouse->products[i].quantity = warehouse->products[i+1].quantity;
        warehouse->products[i].price = warehouse->products[i+1].price;
    }
}

void print_products(Warehouse *warehouse) {
    printf("Name\tQuantity\tPrice\n");
    for (int i = 0; i < warehouse->num_products; i++) {
        printf("%s\t%d\t%.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);
    add_product(&warehouse, "Apples", 100, 0.50);
    add_product(&warehouse, "Oranges", 50, 0.75);
    add_product(&warehouse, "Bananas", 200, 0.25);
    print_products(&warehouse);
    remove_product(&warehouse, 1);
    print_products(&warehouse);
    return 0;
}