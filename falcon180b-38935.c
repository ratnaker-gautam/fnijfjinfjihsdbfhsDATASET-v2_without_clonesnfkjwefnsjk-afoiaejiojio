//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_WAREHOUSES 10
#define MAX_ORDERS 100

typedef struct {
    char name[50];
    int quantity;
} Product;

typedef struct {
    char name[50];
    int location;
} Warehouse;

typedef struct {
    int order_id;
    int warehouse_id;
    Product product;
} Order;

Product products[MAX_PRODUCTS];
Warehouse warehouses[MAX_WAREHOUSES];
Order orders[MAX_ORDERS];

int num_products = 0;
int num_warehouses = 0;
int num_orders = 0;

void add_product(char* name, int quantity) {
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    num_products++;
}

void add_warehouse(char* name, int location) {
    strcpy(warehouses[num_warehouses].name, name);
    warehouses[num_warehouses].location = location;
    num_warehouses++;
}

void add_order(int order_id, int warehouse_id, Product product) {
    orders[num_orders].order_id = order_id;
    orders[num_orders].warehouse_id = warehouse_id;
    orders[num_orders].product = product;
    num_orders++;
}

int main() {
    add_product("Apple", 100);
    add_product("Banana", 50);
    add_product("Cherry", 25);

    add_warehouse("Warehouse A", 1);
    add_warehouse("Warehouse B", 2);
    add_warehouse("Warehouse C", 3);

    add_order(1, 1, (Product){.name = "Apple",.quantity = 10 });
    add_order(2, 2, (Product){.name = "Banana",.quantity = 20 });
    add_order(3, 3, (Product){.name = "Cherry",.quantity = 5 });

    return 0;
}