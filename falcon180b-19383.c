//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50
#define MAX_ORDERS 100

typedef struct {
    char name[50];
    int id;
} Customer;

typedef struct {
    char name[50];
    float price;
} Item;

typedef struct {
    int customer_id;
    int order_id;
    Item items[MAX_ITEMS];
    int num_items;
} Order;

void init_items() {
    Item items[MAX_ITEMS];
    int num_items = 0;

    strcpy(items[num_items].name, "Coffee");
    items[num_items].price = 3.50;
    num_items++;

    strcpy(items[num_items].name, "Tea");
    items[num_items].price = 2.50;
    num_items++;

    strcpy(items[num_items].name, "Cake");
    items[num_items].price = 4.50;
    num_items++;

    strcpy(items[num_items].name, "Sandwich");
    items[num_items].price = 5.50;
    num_items++;
}

void init_customers() {
    Customer customers[MAX_CUSTOMERS];
    int num_customers = 0;

    strcpy(customers[num_customers].name, "John Doe");
    customers[num_customers].id = 1;
    num_customers++;

    strcpy(customers[num_customers].name, "Jane Smith");
    customers[num_customers].id = 2;
    num_customers++;
}

void init_orders() {
    Order orders[MAX_ORDERS];
    int num_orders = 0;
}

int main() {
    init_items();
    init_customers();
    init_orders();

    return 0;
}