//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[30];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Order;

void displayMenu(MenuItem menu[], int menuSize) {
    printf("\n--- Café Menu ---\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("0. Finish order\n");
}

void addItemToOrder(Order *order, MenuItem menu[], int menuSize, int itemIndex, int quantity) {
    if (itemIndex < 0 || itemIndex >= menuSize) {
        printf("Invalid item number.\n");
        return;
    }

    if (order->count < MAX_ITEMS) {
        order->items[order->count] = menu[itemIndex];
        order->items[order->count].quantity = quantity;
        order->count++;
    } else {
        printf("Order limit reached.\n");
    }
}

void printReceipt(Order order) {
    float total = 0.0;
    printf("\n--- Receipt ---\n");
    for (int i = 0; i < order.count; i++) {
        float itemTotal = order.items[i].price * order.items[i].quantity;
        printf("%s x%d - $%.2f\n", order.items[i].name, order.items[i].quantity, itemTotal);
        total += itemTotal;
    }
    printf("Total: $%.2f\n", total);
}

int main() {
    MenuItem menu[] = {
        {"Coffee", 3.00},
        {"Tea", 2.50},
        {"Sandwich", 5.00},
        {"Cake", 4.00},
        {"Juice", 3.50}
    };
    
    int menuSize = sizeof(menu) / sizeof(menu[0]);
    Order order = { .count = 0 };
    int choice, quantity;

    printf("Welcome to the Café Billing System!\n");

    while (1) {
        displayMenu(menu, menuSize);
        printf("Select an item by number: ");
        scanf("%d", &choice);

        if (choice == 0) {
            break; // Exit the loop if the user is done
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        addItemToOrder(&order, menu, menuSize, choice - 1, quantity);
    }

    printReceipt(order);
    printf("Thank you for visiting our café!\n");

    return 0;
}