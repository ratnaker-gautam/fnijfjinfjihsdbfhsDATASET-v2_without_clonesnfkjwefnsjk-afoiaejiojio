//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WAREHOUSES 10
#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50
#define MAX_ORDERS 100
#define MAX_ORDER_LINES 50
#define MAX_LINE_ITEMS 10

// Define structures
typedef struct {
    int id;
    char name[50];
    char address[100];
    int credit_limit;
} customer;

typedef struct {
    int id;
    char name[50];
    char description[100];
    int quantity;
    int price;
} item;

typedef struct {
    int id;
    char name[50];
    char address[100];
    int order_limit;
} warehouse;

typedef struct {
    int id;
    int customer_id;
    int order_date;
    int order_total;
    int order_status;
} order;

typedef struct {
    int id;
    int order_id;
    int item_id;
    int quantity;
    int price;
} order_line;

// Global variables
customer customers[MAX_CUSTOMERS];
item items[MAX_ITEMS];
warehouse warehouses[MAX_WAREHOUSES];
order orders[MAX_ORDERS];
order_line order_lines[MAX_ORDER_LINES];

int num_customers = 0;
int num_items = 0;
int num_warehouses = 0;
int num_orders = 0;
int num_order_lines = 0;

// Functions
void add_customer(customer c) {
    if (num_customers >= MAX_CUSTOMERS) {
        printf("Error: Maximum number of customers reached.\n");
        return;
    }
    customers[num_customers++] = c;
}

void add_item(item i) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    items[num_items++] = i;
}

void add_warehouse(warehouse w) {
    if (num_warehouses >= MAX_WAREHOUSES) {
        printf("Error: Maximum number of warehouses reached.\n");
        return;
    }
    warehouses[num_warehouses++] = w;
}

void add_order(order o) {
    if (num_orders >= MAX_ORDERS) {
        printf("Error: Maximum number of orders reached.\n");
        return;
    }
    orders[num_orders++] = o;
}

void add_order_line(order_line ol) {
    if (num_order_lines >= MAX_ORDER_LINES) {
        printf("Error: Maximum number of order lines reached.\n");
        return;
    }
    order_lines[num_order_lines++] = ol;
}

int main() {
    // Add customers, items, warehouses, orders, and order lines here
    return 0;
}