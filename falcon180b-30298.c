//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_MENU_ITEMS 50
#define MAX_ORDER_ITEMS 10
#define MAX_CUSTOMERS 100
#define MAX_ORDERS 100

typedef struct {
    char name[50];
    char address[100];
    int phone;
} Customer;

typedef struct {
    int id;
    int customerId;
    time_t orderTime;
    int totalPrice;
    int numItems;
    char items[MAX_ORDER_ITEMS][50];
} Order;

typedef struct {
    char name[50];
    int price;
} MenuItem;

int numCustomers = 0;
Customer customers[MAX_CUSTOMERS];

int numMenuItems = 0;
MenuItem menuItems[MAX_MENU_ITEMS];

int numOrders = 0;
Order orders[MAX_ORDERS];

void addCustomer(Customer* customer) {
    strcpy(customer->name, "John Doe");
    strcpy(customer->address, "123 Main St");
    customer->phone = 5551234;
    numCustomers++;
}

void addMenuItem(MenuItem* menuItem) {
    strcpy(menuItem->name, "Hamburger");
    menuItem->price = 5;
    numMenuItems++;
}

void addOrder(Order* order) {
    order->id = numOrders;
    order->customerId = 1;
    order->orderTime = time(NULL);
    order->totalPrice = 0;
    order->numItems = 0;
    numOrders++;
}

void printCustomer(Customer* customer) {
    printf("Customer: %s (%d)\n", customer->name, customer->phone);
}

void printOrder(Order* order) {
    printf("Order #%d placed by %s\n", order->id, customers[order->customerId].name);
    printf("Total price: $%d\n", order->totalPrice);
    for (int i = 0; i < order->numItems; i++) {
        printf("- %s: $%d\n", order->items[i], menuItems[i].price);
    }
}

int main() {
    addCustomer(&customers[0]);
    addMenuItem(&menuItems[0]);
    addOrder(&orders[0]);

    printCustomer(&customers[0]);
    printOrder(&orders[0]);

    return 0;
}