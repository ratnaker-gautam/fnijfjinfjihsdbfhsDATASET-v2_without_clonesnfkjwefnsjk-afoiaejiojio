//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 1000
#define MAX_ORDERS 1000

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

void addCustomer(char* name, int id) {
    strcpy(customers[numCustomers].name, name);
    customers[numCustomers].id = id;
    customers[numCustomers].balance = 0;
    numCustomers++;
}

void addItem(char* name, float price) {
    strcpy(items[numItems].name, name);
    items[numItems].price = price;
    numItems++;
}

void placeOrder(int customerId, int itemId, int quantity) {
    Order* newOrder = &orders[numOrders];
    newOrder->customerId = customerId;
    newOrder->itemId = itemId;
    newOrder->quantity = quantity;
    newOrder->totalPrice = items[itemId].price * quantity;
    numOrders++;
}

void printCustomerBalance(int customerId) {
    Customer* customer = &customers[customerId];
    printf("Customer Balance: $%.2f\n", customer->balance);
}

void printOrder(int orderId) {
    Order* order = &orders[orderId];
    printf("Order Details:\n");
    printf("Customer ID: %d\n", order->customerId);
    printf("Item ID: %d\n", order->itemId);
    printf("Quantity: %d\n", order->quantity);
    printf("Total Price: $%.2f\n", order->totalPrice);
}

int main() {
    addCustomer("John Doe", 1);
    addCustomer("Jane Doe", 2);
    addItem("Coffee", 3.50);
    addItem("Cake", 4.99);
    placeOrder(1, 1, 2);
    placeOrder(2, 1, 1);
    placeOrder(1, 2, 1);
    printCustomerBalance(1);
    printOrder(0);
    printOrder(1);
    printOrder(2);
    return 0;
}