//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 50

typedef struct {
    char name[ITEM_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Menu;

typedef struct {
    MenuItem order[MAX_ITEMS];
    int orderCount;
} Order;

void initializeMenu(Menu *menu) {
    // Sample items in the cafe menu
    snprintf(menu->items[0].name, ITEM_NAME_LENGTH, "Coffee");
    menu->items[0].price = 2.5;
    
    snprintf(menu->items[1].name, ITEM_NAME_LENGTH, "Tea");
    menu->items[1].price = 2.0;

    snprintf(menu->items[2].name, ITEM_NAME_LENGTH, "Sandwich");
    menu->items[2].price = 5.0;

    snprintf(menu->items[3].name, ITEM_NAME_LENGTH, "Cake");
    menu->items[3].price = 3.5;

    snprintf(menu->items[4].name, ITEM_NAME_LENGTH, "Juice");
    menu->items[4].price = 4.0;

    menu->itemCount = 5;
}

void displayMenu(const Menu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void addItemToOrder(Order *order, const Menu *menu, int itemIndex) {
    if (order->orderCount < MAX_ITEMS) {
        order->order[order->orderCount] = menu->items[itemIndex];
        order->orderCount++;
        printf("%s added to your order.\n", menu->items[itemIndex].name);
    } else {
        printf("Cannot add more items to the order.\n");
    }
}

void displayOrder(const Order *order) {
    printf("\n--- Your Order ---\n");
    for (int i = 0; i < order->orderCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, order->order[i].name, order->order[i].price);
    }
}

float calculateTotal(const Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->orderCount; i++) {
        total += order->order[i].price;
    }
    return total;
}

void printReceipt(const Order *order) {
    printf("\n--- Receipt ---\n");
    displayOrder(order);
    printf("Total: $%.2f\n", calculateTotal(order));
    printf("Thank you for visiting our cafe!\n");
}

int main() {
    Menu menu;
    Order order;
    order.orderCount = 0;

    initializeMenu(&menu);

    int choice;
    do {
        displayMenu(&menu);
        printf("Select an item to add to your order (0 to finish): ");
        scanf("%d", &choice);

        if (choice > 0 && choice <= menu.itemCount) {
            addItemToOrder(&order, &menu, choice - 1);
        } else if (choice != 0) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    if (order.orderCount > 0) {
        printReceipt(&order);
    } else {
        printf("No items in the order. Exiting...\n");
    }

    return 0;
}