//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

// Define the structure for each item in the menu
typedef struct {
    char name[50];
    float price;
} MenuItem;

// Define the structure for each order
typedef struct {
    int numItems;
    MenuItem items[MAX_ITEMS];
} Order;

// Function to add an item to the order
void addItem(Order* order, MenuItem item) {
    if (order->numItems < MAX_ITEMS) {
        order->items[order->numItems] = item;
        order->numItems++;
    } else {
        printf("Order is full. Cannot add more items.\n");
    }
}

// Function to calculate the total cost of the order
float calculateTotal(Order order) {
    float total = 0.0;
    for (int i = 0; i < order.numItems; i++) {
        total += order.items[i].price;
    }
    return total;
}

// Function to print the order details
void printOrder(Order order) {
    printf("Order details:\n");
    printf("-----------------\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s - $%.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("Total cost: $%.2f\n", calculateTotal(order));
}

// Function to get the user input for the menu items
void getMenuItems(MenuItem items[]) {
    int numItems = 0;
    printf("Enter the menu items:\n");
    while (numItems < MAX_ITEMS && scanf("%s $%.2f", items[numItems].name, &items[numItems].price) == 2) {
        numItems++;
    }
}

// Main function to run the cafe billing system
int main() {
    MenuItem menuItems[MAX_ITEMS];
    getMenuItems(menuItems);

    int numOrders;
    printf("Enter the number of orders:\n");
    scanf("%d", &numOrders);

    Order orders[numOrders];
    for (int i = 0; i < numOrders; i++) {
        printf("Enter the details for order %d:\n", i+1);
        getMenuItems(orders[i].items);
        printf("Number of items in order %d: %d\n", i+1, orders[i].numItems);
    }

    printf("Printing order details:\n");
    for (int i = 0; i < numOrders; i++) {
        printOrder(orders[i]);
    }

    return 0;
}