//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

// Define the prices of items in the cafe menu
#define COFFEE_PRICE 50
#define TEA_PRICE 30
#define CAKE_PRICE 80
#define COOKIE_PRICE 20

// Define the maximum number of items a customer can order
#define MAX_ITEMS 10

// Define the structure for an item in the order
typedef struct {
    char name[20];
    int quantity;
    float price;
} Item;

// Define the structure for the customer's order
typedef struct {
    char name[20];
    Item items[MAX_ITEMS];
    int numItems;
    float totalPrice;
} Order;

// Function to add an item to the customer's order
void addItem(Order* order, char* name, int quantity) {
    int i;
    for (i = 0; i < order->numItems; i++) {
        if (strcmp(order->items[i].name, name) == 0) {
            order->items[i].quantity += quantity;
            return;
        }
    }
    if (order->numItems >= MAX_ITEMS) {
        printf("Sorry, you can only order up to %d items.\n", MAX_ITEMS);
        return;
    }
    strcpy(order->items[order->numItems].name, name);
    order->items[order->numItems].quantity = quantity;
    order->numItems++;
}

// Function to calculate the total price of the customer's order
void calculateTotalPrice(Order* order) {
    int i;
    order->totalPrice = 0;
    for (i = 0; i < order->numItems; i++) {
        if (strcmp(order->items[i].name, "coffee") == 0) {
            order->totalPrice += COFFEE_PRICE * order->items[i].quantity;
        } else if (strcmp(order->items[i].name, "tea") == 0) {
            order->totalPrice += TEA_PRICE * order->items[i].quantity;
        } else if (strcmp(order->items[i].name, "cake") == 0) {
            order->totalPrice += CAKE_PRICE * order->items[i].quantity;
        } else if (strcmp(order->items[i].name, "cookie") == 0) {
            order->totalPrice += COOKIE_PRICE * order->items[i].quantity;
        }
    }
}

// Function to print the customer's order
void printOrder(Order* order) {
    int i;
    printf("Customer name: %s\n", order->name);
    printf("Items ordered:\n");
    for (i = 0; i < order->numItems; i++) {
        printf("%s: %d x %.2f = %.2f\n", order->items[i].name, order->items[i].quantity, order->items[i].price, order->items[i].price * order->items[i].quantity);
    }
    printf("Total price: %.2f\n", order->totalPrice);
}

// Main function
int main() {
    Order order;
    strcpy(order.name, "John");
    addItem(&order, "coffee", 2);
    addItem(&order, "tea", 1);
    addItem(&order, "cake", 1);
    calculateTotalPrice(&order);
    printOrder(&order);
    return 0;
}