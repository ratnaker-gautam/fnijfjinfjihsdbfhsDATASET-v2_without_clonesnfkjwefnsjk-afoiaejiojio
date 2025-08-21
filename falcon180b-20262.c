//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_SUPPLIERS 100
#define MAX_ORDERS 100
#define MAX_LINE_ITEMS 1000
#define MAX_CUSTOMERS 1000

typedef struct {
    int id;
    char name[50];
    char address[100];
    float balance;
} Customer;

typedef struct {
    int id;
    char name[50];
    char address[100];
    float price;
    int quantity;
} Product;

typedef struct {
    int id;
    char name[50];
    char address[100];
} Supplier;

typedef struct {
    int id;
    int customer_id;
    int supplier_id;
    float total_price;
    char status[20];
    struct {
        int id;
        int quantity;
        float price;
    } line_items[MAX_LINE_ITEMS];
    int num_line_items;
} Order;

typedef struct {
    Customer customers[MAX_CUSTOMERS];
    Product products[MAX_PRODUCTS];
    Supplier suppliers[MAX_SUPPLIERS];
    Order orders[MAX_ORDERS];
} Warehouse;

void initialize_warehouse(Warehouse *warehouse) {
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        warehouse->customers[i].id = i;
        strcpy(warehouse->customers[i].name, "Customer");
        strcpy(warehouse->customers[i].address, "Address");
        warehouse->customers[i].balance = 0;
    }
    for (i = 0; i < MAX_PRODUCTS; i++) {
        warehouse->products[i].id = i;
        strcpy(warehouse->products[i].name, "Product");
        strcpy(warehouse->products[i].address, "Address");
        warehouse->products[i].price = 0;
        warehouse->products[i].quantity = 0;
    }
    for (i = 0; i < MAX_SUPPLIERS; i++) {
        warehouse->suppliers[i].id = i;
        strcpy(warehouse->suppliers[i].name, "Supplier");
        strcpy(warehouse->suppliers[i].address, "Address");
    }
    for (i = 0; i < MAX_ORDERS; i++) {
        warehouse->orders[i].id = i;
        warehouse->orders[i].customer_id = 0;
        warehouse->orders[i].supplier_id = 0;
        warehouse->orders[i].total_price = 0;
        strcpy(warehouse->orders[i].status, "Pending");
        warehouse->orders[i].num_line_items = 0;
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);
    return 0;
}