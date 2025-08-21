//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50
#define MAX_ORDERS 100

typedef struct {
    char name[50];
    int id;
    float balance;
} Customer;

typedef struct {
    char name[50];
    float price;
} Item;

typedef struct {
    int customerId;
    int itemId;
    int quantity;
    float totalPrice;
} Order;

Customer customers[MAX_CUSTOMERS];
Item items[MAX_ITEMS];
Order orders[MAX_ORDERS];

int numCustomers = 0;
int numItems = 0;
int numOrders = 0;

void addCustomer(char* name, int id, float balance) {
    strcpy(customers[numCustomers].name, name);
    customers[numCustomers].id = id;
    customers[numCustomers].balance = balance;
    numCustomers++;
}

void addItem(char* name, float price) {
    strcpy(items[numItems].name, name);
    items[numItems].price = price;
    numItems++;
}

void placeOrder(int customerId, int itemId, int quantity) {
    Order newOrder;
    newOrder.customerId = customerId;
    newOrder.itemId = itemId;
    newOrder.quantity = quantity;
    newOrder.totalPrice = items[itemId].price * quantity;

    for (int i = 0; i < numOrders; i++) {
        if (orders[i].customerId == customerId && orders[i].itemId == itemId) {
            orders[i].quantity += quantity;
            orders[i].totalPrice += newOrder.totalPrice;
            return;
        }
    }

    orders[numOrders] = newOrder;
    numOrders++;
}

void printCustomerOrders(int customerId) {
    for (int i = 0; i < numOrders; i++) {
        if (orders[i].customerId == customerId) {
            printf("Order %d: %s - %d units - $%.2f\n", i+1, items[orders[i].itemId].name, orders[i].quantity, orders[i].totalPrice);
        }
    }
}

int main() {
    addCustomer("John Doe", 1, 100.00);
    addCustomer("Jane Smith", 2, 200.00);

    addItem("Coffee", 2.50);
    addItem("Pastry", 3.00);

    placeOrder(1, 0, 1);
    placeOrder(1, 1, 2);
    placeOrder(2, 0, 3);

    printCustomerOrders(1);
    printCustomerOrders(2);

    return 0;
}