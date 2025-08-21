//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct {
    char name[30];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Order;

void displayMenu(MenuItem menu[], int menuSize) {
    printf("\nCafe Menu:\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("Enter 0 to finish selecting items.\n");
}

void addItemToOrder(Order* order, MenuItem menu[], int itemIndex) {
    if (order->itemCount < MAX_ITEMS) {
        order->items[order->itemCount] = menu[itemIndex];
        order->itemCount++;
        printf("Added %s to your order.\n", menu[itemIndex].name);
    } else {
        printf("Order limit reached! Cannot add more items.\n");
    }
}

float calculateTotal(Order* order) {
    float total = 0.0f;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].price;
    }
    return total;
}

void printBill(Order* order) {
    printf("\nYour Bill:\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s - $%.2f\n", order->items[i].name, order->items[i].price);
    }
    printf("Total: $%.2f\n", calculateTotal(order));
}

int main() {
    MenuItem menu[] = {
        {"Coffee", 2.50},
        {"Tea", 1.75},
        {"Sandwich", 5.00},
        {"Cake", 3.25},
        {"Burger", 6.50},
        {"Pasta", 7.00},
        {"Salad", 4.50},
        {"Soda", 1.25},
        {"Juice", 2.00},
        {"Ice Cream", 3.75}
    };
    int menuSize = sizeof(menu) / sizeof(menu[0]);
    Order order = {{0}, 0}; // Initialize order with no items

    int choice;
    do {
        displayMenu(menu, menuSize);
        printf("Select an item by number (1-%d or 0 to finish): ", menuSize);
        scanf("%d", &choice);

        if (choice > 0 && choice <= menuSize) {
            addItemToOrder(&order, menu, choice - 1);
        } else if (choice != 0) {
            printf("Invalid choice, please try again.\n");
        }
    } while (choice != 0);

    if (order.itemCount > 0) {
        printBill(&order);
    } else {
        printf("No items selected. Thank you!\n");
    }

    return 0;
}