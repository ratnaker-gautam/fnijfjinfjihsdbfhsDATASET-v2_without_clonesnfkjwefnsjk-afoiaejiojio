//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STORAGE_CAPACITY 100
#define MAX_NUM_PRODUCTS 10
#define MAX_NUM_CUSTOMERS 10

typedef struct {
    int id;
    char name[50];
    char address[100];
    int credit_limit;
} Customer;

typedef struct {
    int id;
    char name[50];
    int price;
    int quantity;
} Product;

typedef struct {
    int id;
    int quantity;
    float cost;
} Order;

typedef struct {
    Customer customers[MAX_NUM_CUSTOMERS];
    Product products[MAX_NUM_PRODUCTS];
    Order orders[MAX_STORAGE_CAPACITY];
    int num_customers;
    int num_products;
    int num_orders;
} Warehouse;

void create_customer(Warehouse* w, int id, char* name, char* address, int credit_limit) {
    Customer* c = &w->customers[w->num_customers];
    c->id = id;
    strcpy(c->name, name);
    strcpy(c->address, address);
    c->credit_limit = credit_limit;
    w->num_customers++;
}

void create_product(Warehouse* w, int id, char* name, int price, int quantity) {
    Product* p = &w->products[w->num_products];
    p->id = id;
    strcpy(p->name, name);
    p->price = price;
    p->quantity = quantity;
    w->num_products++;
}

void create_order(Warehouse* w, int id, int quantity, float cost) {
    Order* o = &w->orders[w->num_orders];
    o->id = id;
    o->quantity = quantity;
    o->cost = cost;
    w->num_orders++;
}

int main() {
    Warehouse w;
    w.num_customers = 0;
    w.num_products = 0;
    w.num_orders = 0;

    create_customer(&w, 1, "John Doe", "123 Main St", 1000);
    create_customer(&w, 2, "Jane Smith", "456 Elm St", 2000);

    create_product(&w, 1, "Widget", 10, 100);
    create_product(&w, 2, "Gadget", 20, 50);

    create_order(&w, 1, 10, 100.00);
    create_order(&w, 2, 5, 50.00);

    return 0;
}