//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_SIZE 100
#define MAX_CUSTOMER_SIZE 100

typedef struct {
    char name[MAX_ITEM_SIZE];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[MAX_CUSTOMER_SIZE];
    int customerID;
} Customer;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    Customer customers[MAX_CUSTOMER_SIZE];
    int numItems;
    int numCustomers;
} Warehouse;

void initWarehouse(Warehouse* warehouse) {
    warehouse->numItems = 0;
    warehouse->numCustomers = 0;
}

int addItem(Warehouse* warehouse, char* name, int quantity, float price) {
    if (warehouse->numItems >= MAX_WAREHOUSE_SIZE) {
        return -1;
    }

    Item item;
    strcpy(item.name, name);
    item.quantity = quantity;
    item.price = price;

    warehouse->items[warehouse->numItems++] = item;

    return 0;
}

int addCustomer(Warehouse* warehouse, char* name, int customerID) {
    if (warehouse->numCustomers >= MAX_CUSTOMER_SIZE) {
        return -1;
    }

    Customer customer;
    strcpy(customer.name, name);
    customer.customerID = customerID;

    warehouse->customers[warehouse->numCustomers++] = customer;

    return 0;
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, "Apples", 100, 0.5);
    addItem(&warehouse, "Oranges", 50, 0.8);

    addCustomer(&warehouse, "John", 1);
    addCustomer(&warehouse, "Jane", 2);

    return 0;
}