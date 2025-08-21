//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Order;

void initializeMenu(MenuItem menu[], int *itemCount) {
    strcpy(menu[0].name, "Coffee");
    menu[0].price = 2.5;
    strcpy(menu[1].name, "Tea");
    menu[1].price = 1.5;
    strcpy(menu[2].name, "Sandwich");
    menu[2].price = 3.0;
    strcpy(menu[3].name, "Cake");
    menu[3].price = 2.0;
    *itemCount = 4;
}

void displayMenu(MenuItem menu[], int itemCount) {
    printf("\n--- Café Menu ---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

int addItemToOrder(Order *order, MenuItem menu[], int itemCount, int menuIndex, int quantity) {
    if (order->itemCount < MAX_ITEMS && menuIndex >= 0 && menuIndex < itemCount) {
        order->items[order->itemCount] = menu[menuIndex];
        order->items[order->itemCount].quantity = quantity;
        order->itemCount++;
        return 1;
    }
    return 0;
}

float calculateTotal(Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        total += order->items[i].price * order->items[i].quantity;
    }
    return total;
}

void printReceipt(Order *order) {
    printf("\n--- Receipt ---\n");
    for (int i = 0; i < order->itemCount; i++) {
        printf("%s (x%d) - $%.2f\n", order->items[i].name, order->items[i].quantity, order->items[i].price * order->items[i].quantity);
    }
    printf("Total Amount Due: $%.2f\n", calculateTotal(order));
    printf("-----------------\n");
}

void clearOrder(Order *order) {
    order->itemCount = 0;
}

int main() {
    MenuItem menu[MAX_ITEMS];
    Order order;
    int itemCount;
    int choice, quantity;
    char continueOrder;

    initializeMenu(menu, &itemCount);

    do {
        displayMenu(menu, itemCount);

        printf("Enter the item number to order (0 to finish): ");
        scanf("%d", &choice);
        if (choice == 0) break;

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        if (addItemToOrder(&order, menu, itemCount, choice - 1, quantity)) {
            printf("Added to your order!\n");
        } else {
            printf("Failed to add item to order. Try again.\n");
        }

        printf("Do you want to add more items? (y/n): ");
        scanf(" %c", &continueOrder);
    } while (continueOrder == 'y' || continueOrder == 'Y');

    printReceipt(&order);
    clearOrder(&order);

    return 0;
}