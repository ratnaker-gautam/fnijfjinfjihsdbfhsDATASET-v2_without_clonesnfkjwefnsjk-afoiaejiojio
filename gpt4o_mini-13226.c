//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} CafeMenu;

typedef struct {
    MenuItem orderedItems[MAX_ITEMS];
    int orderedCount;
    float total;
} Order;

void initializeMenu(CafeMenu *menu) {
    strcpy(menu->items[0].name, "Coffee");
    menu->items[0].price = 2.50;
    strcpy(menu->items[1].name, "Tea");
    menu->items[1].price = 1.50;
    strcpy(menu->items[2].name, "Sandwich");
    menu->items[2].price = 3.00;
    strcpy(menu->items[3].name, "Cake");
    menu->items[3].price = 2.00;
    strcpy(menu->items[4].name, "Juice");
    menu->items[4].price = 2.75;
    
    menu->itemCount = 5;
}

void displayMenu(CafeMenu *menu) {
    printf("---- Cafe Menu ----\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("--------------------\n");
}

void takeOrder(CafeMenu *menu, Order *order) {
    int choice;
    while (1) {
        printf("Select an item to order (1-%d) or 0 to finish: ", menu->itemCount);
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > menu->itemCount) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        order->orderedItems[order->orderedCount] = menu->items[choice - 1];
        order->total += menu->items[choice - 1].price;
        order->orderedCount++;
        printf("Added %s to your order.\n", menu->items[choice - 1].name);
    }
}

void displayBill(Order *order) {
    printf("\n---- Your Order ----\n");
    for (int i = 0; i < order->orderedCount; i++) {
        printf("%s - $%.2f\n", order->orderedItems[i].name, order->orderedItems[i].price);
    }
    printf("--------------------\n");
    printf("Total: $%.2f\n", order->total);
}

int main() {
    CafeMenu menu;
    Order order;
    order.orderedCount = 0;
    order.total = 0.0;

    initializeMenu(&menu);

    char continueOrder;
    do {
        displayMenu(&menu);
        takeOrder(&menu, &order);
        displayBill(&order);

        printf("Would you like to place another order? (y/n): ");
        scanf(" %c", &continueOrder);

        // Reset order for a new customer
        if (continueOrder == 'y' || continueOrder == 'Y') {
            order.orderedCount = 0;
            order.total = 0.0;
        }

    } while (continueOrder == 'y' || continueOrder == 'Y');

    printf("Thank you for visiting our cafe!\n");
    return 0;
}