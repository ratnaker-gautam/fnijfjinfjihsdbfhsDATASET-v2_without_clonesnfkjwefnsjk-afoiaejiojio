//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be ordered
#define MAX_ITEMS 50

// Define the structure for a menu item
typedef struct {
    char name[50];
    float price;
} MenuItem;

// Define the structure for an order
typedef struct {
    int numItems;
    MenuItem items[MAX_ITEMS];
} Order;

// Function to add an item to an order
void addItem(Order* order, MenuItem item) {
    if (order->numItems >= MAX_ITEMS) {
        printf("Sorry, you can only order up to %d items.\n", MAX_ITEMS);
        return;
    }
    order->items[order->numItems++] = item;
}

// Function to print an order
void printOrder(Order order) {
    printf("Order:\n");
    for (int i = 0; i < order.numItems; i++) {
        printf("%s - $%.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("Total: $%.2f\n", order.items[0].price * order.numItems);
}

// Function to prompt the user for input and handle errors
int getInput(char* prompt, char* input, int maxLen) {
    printf("%s: ", prompt);
    fgets(input, maxLen, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character from input
    return 1;
}

int main() {
    // Define the menu items
    MenuItem menuItems[] = {
        {"Coffee", 2.99},
        {"Tea", 1.99},
        {"Cake", 3.99}
    };

    // Initialize an order
    Order order = {0};

    // Print the menu
    printf("Welcome to the Cafe!\n");
    for (int i = 0; i < sizeof(menuItems) / sizeof(MenuItem); i++) {
        printf("%d. %s - $%.2f\n", i+1, menuItems[i].name, menuItems[i].price);
    }

    // Prompt the user for their order
    char input[50];
    while (1) {
        int choice;
        if (getInput("Enter the number of the item you want to order: ", input, 50) == 0) {
            printf("Invalid input. Please try again.\n");
            continue;
        }
        choice = atoi(input) - 1;
        if (choice >= 0 && choice < sizeof(menuItems) / sizeof(MenuItem)) {
            addItem(&order, menuItems[choice]);
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    // Print the order
    printOrder(order);

    return 0;
}