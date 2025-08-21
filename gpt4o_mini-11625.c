//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int totalItems;
} Menu;

typedef struct {
    int itemCounts[MAX_ITEMS];
    int totalItems;
    float totalAmount;
} Order;

void initializeMenu(Menu *menu) {
    menu->totalItems = 0;

    strcpy(menu->items[menu->totalItems].name, "Coffee");
    menu->items[menu->totalItems].price = 2.50;
    menu->totalItems++;

    strcpy(menu->items[menu->totalItems].name, "Tea");
    menu->items[menu->totalItems].price = 1.75;
    menu->totalItems++;

    strcpy(menu->items[menu->totalItems].name, "Sandwich");
    menu->items[menu->totalItems].price = 5.00;
    menu->totalItems++;

    strcpy(menu->items[menu->totalItems].name, "Cake");
    menu->items[menu->totalItems].price = 3.25;
    menu->totalItems++;
}

void printMenu(Menu *menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->totalItems; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("\n");
}

void takeOrder(Menu *menu, Order *order) {
    int choice, quantity;

    printf("Enter the number of items you want to order (0 to finish): ");
    while (1) {
        scanf("%d", &choice);
        if (choice == 0) break;

        if (choice > 0 && choice <= menu->totalItems) {
            printf("Enter quantity for %s: ", menu->items[choice - 1].name);
            scanf("%d", &quantity);
            order->itemCounts[choice - 1] += quantity;
            order->totalItems += quantity;
            order->totalAmount += menu->items[choice - 1].price * quantity;
        } else {
            printf("Invalid choice, please choose again.\n");
        }
    }
}

void printBill(Order *order, Menu *menu) {
    printf("\nBill Summary:\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < menu->totalItems; i++) {
        if (order->itemCounts[i] > 0) {
            printf("%s - %d x $%.2f = $%.2f\n", menu->items[i].name,
                order->itemCounts[i],
                menu->items[i].price,
                order->itemCounts[i] * menu->items[i].price);
        }
    }
    printf("-----------------------------------\n");
    printf("Total Amount: $%.2f\n", order->totalAmount);
    printf("-----------------------------------\n");
}

int main() {
    Menu menu;
    Order order;
    memset(&order, 0, sizeof(Order));

    initializeMenu(&menu);
    printMenu(&menu);
    takeOrder(&menu, &order);
    printBill(&order, &menu);

    return 0;
}