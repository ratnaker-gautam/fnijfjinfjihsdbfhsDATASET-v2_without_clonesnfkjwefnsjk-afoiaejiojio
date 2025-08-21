//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    MenuItem orderedItems[MAX_ITEMS];
    int orderedCount;
    float totalAmount;
} Order;

// Function to initialize the menu
void initializeMenu(Menu *menu) {
    menu->count = 0;

    // Adding items to the menu
    strcpy(menu->items[menu->count].name, "Espresso");
    menu->items[menu->count++].price = 2.5;

    strcpy(menu->items[menu->count].name, "Latte");
    menu->items[menu->count++].price = 3.5;

    strcpy(menu->items[menu->count].name, "Cappuccino");
    menu->items[menu->count++].price = 3.0;

    strcpy(menu->items[menu->count].name, "Mocha");
    menu->items[menu->count++].price = 3.5;

    strcpy(menu->items[menu->count].name, "Tea");
    menu->items[menu->count++].price = 1.5;

    strcpy(menu->items[menu->count].name, "Croissant");
    menu->items[menu->count++].price = 2.0;

    strcpy(menu->items[menu->count].name, "Sandwich");
    menu->items[menu->count++].price = 4.0;

    strcpy(menu->items[menu->count].name, "Chocolate Cake");
    menu->items[menu->count++].price = 2.5;
}

// Function to display the menu
void displayMenu(Menu *menu) {
    printf("\nWelcome to the C Cafe!\n");
    printf("Here is our menu:\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

// Function to take an order
void takeOrder(Menu *menu, Order *order) {
    order->orderedCount = 0;
    order->totalAmount = 0.0;
    int choice = 0;

    while (choice != -1) {
        printf("Please enter the item number to order (or -1 to finish): ");
        scanf("%d", &choice);

        if (choice > 0 && choice <= menu->count) {
            order->orderedItems[order->orderedCount] = menu->items[choice - 1];
            order->totalAmount += menu->items[choice - 1].price;
            order->orderedCount++;
            printf("Added %s to your order.\n", menu->items[choice - 1].name);
        } else if (choice == -1) {
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
}

// Function to print the bill
void printBill(Order *order) {
    printf("\nYour Order Summary:\n");
    for (int i = 0; i < order->orderedCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, order->orderedItems[i].name, order->orderedItems[i].price);
    }
    printf("Total Amount: $%.2f\n", order->totalAmount);
}

int main() {
    Menu cafeMenu;
    Order customerOrder;

    // Initialize the menu
    initializeMenu(&cafeMenu);

    // Display the menu
    displayMenu(&cafeMenu);

    // Take the order from the customer
    takeOrder(&cafeMenu, &customerOrder);

    // Print the final bill
    printBill(&customerOrder);

    printf("Thank you for visiting C Cafe! Have a wonderful day!\n");
    return 0;
}