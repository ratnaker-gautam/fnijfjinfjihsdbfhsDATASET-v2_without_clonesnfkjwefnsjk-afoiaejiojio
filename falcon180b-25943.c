//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_CUSTOMERS 100
#define MAX_ORDERS 1000
#define MAX_MENU_ITEMS 100

typedef struct {
    char name[50];
    int price;
    int quantity;
} MenuItem;

typedef struct {
    int customerID;
    char name[50];
    int totalPrice;
} CustomerOrder;

typedef struct {
    int orderID;
    CustomerOrder order;
    int numItems;
    MenuItem items[MAX_MENU_ITEMS];
} Order;

int numCustomers = 0;
int numOrders = 0;

void addCustomer(char* name) {
    numCustomers++;
    printf("Customer added: %s\n", name);
}

void removeCustomer(int customerID) {
    printf("Customer removed: %d\n", customerID);
    numCustomers--;
}

void addOrder(int customerID, int numItems, MenuItem items[MAX_MENU_ITEMS]) {
    numOrders++;
    printf("Order placed by customer %d\n", customerID);
    for (int i = 0; i < numItems; i++) {
        printf("Item: %s - Price: %d - Quantity: %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void removeOrder(int orderID) {
    printf("Order removed: %d\n", orderID);
    numOrders--;
}

int main() {
    addCustomer("John");
    addCustomer("Jane");

    int customerID = 1;
    addOrder(customerID, 2, (MenuItem[]){{"Coffee", 50, 1}, {"Cake", 100, 1}});

    removeOrder(1);

    return 0;
}