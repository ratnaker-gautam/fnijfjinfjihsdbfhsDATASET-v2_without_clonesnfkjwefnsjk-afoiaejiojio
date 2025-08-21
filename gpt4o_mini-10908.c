//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

// Struct to store item information
typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

// Struct to store customer order
typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Order;

// Function to create the menu
void createMenu(MenuItem menu[], int *itemCount) {
    strcpy(menu[(*itemCount)++].name, "Holographic Coffee");
    menu[*itemCount - 1].price = 5.99;

    strcpy(menu[(*itemCount)++].name, "Quantum Sandwich");
    menu[*itemCount - 1].price = 7.49;

    strcpy(menu[(*itemCount)++].name, "Virtual Tea");
    menu[*itemCount - 1].price = 3.75;

    strcpy(menu[(*itemCount)++].name, "Techno Muffin");
    menu[*itemCount - 1].price = 2.99;

    strcpy(menu[(*itemCount)++].name, "Cyborg Smoothie");
    menu[*itemCount - 1].price = 4.49;
}

// Function to display the menu
void displayMenu(MenuItem menu[], int itemCount) {
    printf("\n--- Futuristic Cafe Menu ---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("----------------------------\n");
}

// Function to add an item to the order
void addItemToOrder(Order *order, MenuItem menu[], int itemIndex) {
    if (order->itemCount < MAX_ITEMS) {
        order->items[order->itemCount++] = menu[itemIndex];
        printf("%s has been added to your order.\n", menu[itemIndex].name);
    } else {
        printf("Your order is full. Can't add more items.\n");
    }
}

// Function to calculate total price of the order
float calculateTotal(Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].price;
    }
    return total;
}

// Function to print the receipt
void printReceipt(Order *order) {
    printf("\n--- Your Order Receipt ---\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
    printf("---------------------------\n");
    printf("Total: $%.2f\n", calculateTotal(order));
}

int main() {
    MenuItem menu[MAX_ITEMS];
    Order order;
    order.itemCount = 0;

    int itemCount = 0;
    createMenu(menu, &itemCount);

    int choice;
    do {
        displayMenu(menu, itemCount);
        printf("Select an item to add to your order (0 to finish): ");
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= itemCount) {
            addItemToOrder(&order, menu, choice - 1);
        } else if (choice > 0) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    printReceipt(&order);
    
    return 0;
}