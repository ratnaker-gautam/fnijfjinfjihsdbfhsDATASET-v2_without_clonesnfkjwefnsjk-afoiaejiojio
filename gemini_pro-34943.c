//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to store menu items
typedef struct MenuItem {
    char name[50];
    float price;
} MenuItem;

// Structure to store an order
typedef struct Order {
    char customerName[50];
    int numItems;
    MenuItem items[10];
    float totalCost;
} Order;

// Function to print the menu
void printMenu(MenuItem items[], int numItems) {
    for (int i = 0; i < numItems; i++) {
        printf("%s - %.2f\n", items[i].name, items[i].price);
    }
}

// Function to get the customer's order
Order getOrder(MenuItem items[], int numItems) {
    Order order;

    // Get the customer's name
    printf("Enter your name: ");
    gets(order.customerName);

    // Get the number of items the customer wants to order
    printf("How many items would you like to order? ");
    scanf("%d", &order.numItems);

    // Get the items the customer wants to order
    for (int i = 0; i < order.numItems; i++) {
        printf("Enter the name of item %d: ", i + 1);
        gets(order.items[i].name);

        // Find the item in the menu and get its price
        int itemIndex = -1;
        for (int j = 0; j < numItems; j++) {
            if (strcmp(order.items[i].name, items[j].name) == 0) {
                itemIndex = j;
                break;
            }
        }

        if (itemIndex == -1) {
            printf("Item not found.\n");
            i--;
        } else {
            order.items[i].price = items[itemIndex].price;
        }
    }

    // Calculate the total cost of the order
    order.totalCost = 0;
    for (int i = 0; i < order.numItems; i++) {
        order.totalCost += order.items[i].price;
    }

    return order;
}

// Function to print the order
void printOrder(Order order) {
    printf("Customer name: %s\n", order.customerName);
    printf("Items ordered:\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s - %.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("Total cost: %.2f\n", order.totalCost);
}

// Main function
int main() {
    // Define the menu items
    MenuItem items[] = {
        {"Coffee", 2.50},
        {"Tea", 2.00},
        {"Cake", 3.00},
    };
    int numItems = sizeof(items) / sizeof(MenuItem);

    // Print the menu
    printMenu(items, numItems);

    // Get the customer's order
    Order order = getOrder(items, numItems);

    // Print the order
    printOrder(order);

    return 0;
}