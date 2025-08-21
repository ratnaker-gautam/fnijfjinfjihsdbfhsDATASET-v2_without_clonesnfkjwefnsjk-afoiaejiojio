//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_WAREHOUSES 10

typedef struct {
    char name[50];
    int quantity;
    float price;
} product;

typedef struct {
    char name[50];
    product products[MAX_PRODUCTS];
    int num_products;
} warehouse;

warehouse warehouses[MAX_WAREHOUSES];
int num_warehouses = 0;

void add_warehouse(char* name) {
    strcpy(warehouses[num_warehouses].name, name);
    warehouses[num_warehouses].num_products = 0;
    num_warehouses++;
}

void add_product(char* warehouse_name, char* product_name, int quantity, float price) {
    int i;
    for (i = 0; i < num_warehouses; i++) {
        if (strcmp(warehouses[i].name, warehouse_name) == 0) {
            strcpy(warehouses[i].products[warehouses[i].num_products].name, product_name);
            warehouses[i].products[warehouses[i].num_products].quantity = quantity;
            warehouses[i].products[warehouses[i].num_products].price = price;
            warehouses[i].num_products++;
            break;
        }
    }
}

void print_warehouse(char* name) {
    int i;
    for (i = 0; i < num_warehouses; i++) {
        if (strcmp(warehouses[i].name, name) == 0) {
            printf("Warehouse: %s\n", warehouses[i].name);
            for (int j = 0; j < warehouses[i].num_products; j++) {
                printf("    Product: %s\n", warehouses[i].products[j].name);
                printf("    Quantity: %d\n", warehouses[i].products[j].quantity);
                printf("    Price: %.2f\n", warehouses[i].products[j].price);
            }
            break;
        }
    }
}

void print_all_warehouses() {
    int i;
    for (i = 0; i < num_warehouses; i++) {
        printf("Warehouse: %s\n", warehouses[i].name);
        for (int j = 0; j < warehouses[i].num_products; j++) {
            printf("    Product: %s\n", warehouses[i].products[j].name);
            printf("    Quantity: %d\n", warehouses[i].products[j].quantity);
            printf("    Price: %.2f\n", warehouses[i].products[j].price);
        }
    }
}

int main() {
    add_warehouse("Warehouse A");
    add_warehouse("Warehouse B");
    add_product("Warehouse A", "Product 1", 10, 10.00);
    add_product("Warehouse A", "Product 2", 20, 20.00);
    add_product("Warehouse B", "Product 3", 30, 30.00);
    add_product("Warehouse B", "Product 4", 40, 40.00);

    print_warehouse("Warehouse A");
    printf("\n");
    print_warehouse("Warehouse B");
    printf("\n");
    print_all_warehouses();

    return 0;
}