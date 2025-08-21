//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 100

// Define the structure for an item in the menu
typedef struct {
    char name[50];
    float price;
} Item;

// Define the structure for an order
typedef struct {
    int numItems;
    Item items[MAX_ITEMS];
} Order;

void printMenu(Item menu[], int numItems) {
    // Print the menu
    printf("Welcome to the C Cafe!\n\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void addItem(Order* order, Item menu[], int numItems) {
    // Add an item to the order
    int choice;
    printf("Enter the number of the item you want to order: ");
    scanf("%d", &choice);
    choice--; // Convert to 0-based indexing

    if (choice >= 0 && choice < numItems) {
        strcpy(order->items[order->numItems].name, menu[choice].name);
        order->items[order->numItems].price = menu[choice].price;
        order->numItems++;
    } else {
        printf("Invalid choice.\n");
    }
}

void displayOrder(Order order) {
    // Display the current order
    printf("\nYour order:\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s - $%.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("Total: $%.2f\n", order.items[0].price * order.numItems);
}

void main() {
    // Initialize the menu
    Item menu[] = {{"Coffee", 2.50}, {"Tea", 1.75}, {"Cake", 3.99}};
    int numItems = sizeof(menu) / sizeof(menu[0]);

    // Initialize the order
    Order order = {0};

    // Print the menu and take the customer's order
    printMenu(menu, numItems);
    while (order.numItems == 0) {
        addItem(&order, menu, numItems);
    }

    // Display the order and calculate the total
    displayOrder(order);

    // Print a cheerful message
    printf("\nThank you for visiting the C Cafe! Have a great day!\n");
}