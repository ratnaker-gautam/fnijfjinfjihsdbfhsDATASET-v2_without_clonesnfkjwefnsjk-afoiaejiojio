//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define the structure for a menu item
typedef struct {
    char name[50];
    double price;
} MenuItem;

// Define the structure for an order
typedef struct {
    int numItems;
    MenuItem items[MAX_ITEMS];
} Order;

// Function to print the menu
void printMenu(MenuItem menuItems[], int numItems) {
    printf("Sherlock's Cafe Menu:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - $%.2f\n", i+1, menuItems[i].name, menuItems[i].price);
    }
}

// Function to take an order
void takeOrder(Order order) {
    printf("Welcome to Sherlock's Cafe! What can I get for you today?\n");
    int numItems = 0;
    while (numItems < MAX_ITEMS && numItems < order.numItems) {
        printf("Enter the number of the item you would like to order: ");
        scanf("%d", &order.items[numItems].name);
        printf("Enter the price of the item: $");
        scanf("%lf", &order.items[numItems].price);
        numItems++;
    }
}

// Function to calculate the total cost of an order
double calculateTotal(Order order) {
    double total = 0.0;
    for (int i = 0; i < order.numItems; i++) {
        total += order.items[i].price;
    }
    return total;
}

// Function to print an order receipt
void printReceipt(Order order) {
    printf("Order Receipt:\n");
    printf("------------------------\n");
    printf("Item\tPrice\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s\t$%.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("------------------------\n");
    printf("Total Cost: $%.2f\n", calculateTotal(order));
}

int main() {
    // Define the menu items
    MenuItem menuItems[] = {{"Coffee", 2.50}, {"Tea", 1.75}, {"Pastry", 3.25}};
    int numMenuItems = sizeof(menuItems) / sizeof(MenuItem);

    // Initialize an order with no items
    Order order = {0, {{0}}};

    // Print the menu
    printMenu(menuItems, numMenuItems);

    // Take the order
    takeOrder(order);

    // Print the receipt
    printReceipt(order);

    return 0;
}