//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} CafeMenu;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    MenuItem orderedItems[MAX_ITEMS];
    int orderCount;
    float totalBill;
} CustomerOrder;

void initializeMenu(CafeMenu *menu) {
    strcpy(menu->items[0].name, "Espresso");
    menu->items[0].price = 1.50;
    strcpy(menu->items[1].name, "Latte");
    menu->items[1].price = 2.50;
    strcpy(menu->items[2].name, "Cappuccino");
    menu->items[2].price = 3.00;
    strcpy(menu->items[3].name, "Sandwich");
    menu->items[3].price = 5.00;
    strcpy(menu->items[4].name, "Wrap");
    menu->items[4].price = 6.00;
    menu->itemCount = 5; // Total number of items in the menu
}

void displayMenu(CafeMenu *menu) {
    printf("Welcome to the Cafe! Here's our menu:\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void addOrder(CustomerOrder *order, MenuItem item) {
    order->orderedItems[order->orderCount] = item;
    order->orderCount++;
    order->totalBill += item.price;
}

void applyDiscount(CustomerOrder *order) {
    if (order->totalBill > 15.00) {
        order->totalBill *= 0.90; // Apply a 10% discount
        printf("Surprise! You received a 10%% discount!\n");
    }
}

void printBill(CustomerOrder *order) {
    printf("\nBill for %s:\n", order->customerName);
    for (int i = 0; i < order->orderCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, order->orderedItems[i].name, order->orderedItems[i].price);
    }
    printf("Total bill: $%.2f\n", order->totalBill);
}

int main() {
    CafeMenu menu;
    initializeMenu(&menu);

    CustomerOrder order;
    order.orderCount = 0;
    order.totalBill = 0.0;

    printf("Please enter your name: ");
    fgets(order.customerName, MAX_NAME_LENGTH, stdin);
    order.customerName[strcspn(order.customerName, "\n")] = '\0'; // Remove newline character

    while (1) {
        displayMenu(&menu);
        printf("Please select an item to order (1-%d, or 0 to finish): ", menu.itemCount);
        int choice;
        scanf("%d", &choice);

        if (choice == 0) {
            break; // Finish ordering
        } else if (choice < 1 || choice > menu.itemCount) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }

        addOrder(&order, menu.items[choice - 1]);
        printf("%s has been added to your order.\n", menu.items[choice - 1].name);
    }

    applyDiscount(&order);
    printBill(&order);
    printf("Thank you for visiting the cafe! Have a great day!\n");

    return 0;
}