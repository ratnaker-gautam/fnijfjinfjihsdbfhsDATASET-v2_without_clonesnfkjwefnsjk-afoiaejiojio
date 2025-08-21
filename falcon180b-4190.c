//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_WAREHOUSES 10
#define MAX_CUSTOMERS 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    int id;
    char name[50];
    int capacity;
} Warehouse;

typedef struct {
    int id;
    char name[50];
    int credit_limit;
} Customer;

int num_warehouses = 0;
Warehouse warehouses[MAX_WAREHOUSES];

int add_warehouse(char* name, int capacity) {
    if (num_warehouses >= MAX_WAREHOUSES) {
        printf("Error: Maximum number of warehouses reached.\n");
        return -1;
    }

    strcpy(warehouses[num_warehouses].name, name);
    warehouses[num_warehouses].id = num_warehouses + 1;
    warehouses[num_warehouses].capacity = capacity;

    num_warehouses++;

    return 0;
}

int get_warehouse_id(char* name) {
    for (int i = 0; i < num_warehouses; i++) {
        if (strcmp(warehouses[i].name, name) == 0) {
            return warehouses[i].id;
        }
    }

    return -1;
}

int num_items = 0;
Item items[MAX_ITEMS];

int add_item(int id, char* name, int quantity, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return -1;
    }

    strcpy(items[num_items].name, name);
    items[num_items].id = id;
    items[num_items].quantity = quantity;
    items[num_items].price = price;

    num_items++;

    return 0;
}

int get_item_id(char* name) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].id;
        }
    }

    return -1;
}

int num_customers = 0;
Customer customers[MAX_CUSTOMERS];

int add_customer(char* name, int credit_limit) {
    if (num_customers >= MAX_CUSTOMERS) {
        printf("Error: Maximum number of customers reached.\n");
        return -1;
    }

    strcpy(customers[num_customers].name, name);
    customers[num_customers].id = num_customers + 1;
    customers[num_customers].credit_limit = credit_limit;

    num_customers++;

    return 0;
}

int get_customer_id(char* name) {
    for (int i = 0; i < num_customers; i++) {
        if (strcmp(customers[i].name, name) == 0) {
            return customers[i].id;
        }
    }

    return -1;
}

int main() {
    add_warehouse("Main Warehouse", 10000);
    add_item(1, "iPhone", 100, 999.99);
    add_customer("John Doe", 10000);

    int warehouse_id = get_warehouse_id("Main Warehouse");
    int item_id = get_item_id("iPhone");
    int customer_id = get_customer_id("John Doe");

    printf("Warehouse ID: %d\n", warehouse_id);
    printf("Item ID: %d\n", item_id);
    printf("Customer ID: %d\n", customer_id);

    return 0;
}