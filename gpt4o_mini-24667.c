//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Claude Shannon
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
} Order;

void initializeMenu(Menu* menu) {
    menu->count = 0;

    if (menu->count < MAX_ITEMS) {
        strcpy(menu->items[menu->count].name, "Coffee");
        menu->items[menu->count].price = 2.50;
        menu->count++;
    }

    if (menu->count < MAX_ITEMS) {
        strcpy(menu->items[menu->count].name, "Tea");
        menu->items[menu->count].price = 1.75;
        menu->count++;
    }

    if (menu->count < MAX_ITEMS) {
        strcpy(menu->items[menu->count].name, "Sandwich");
        menu->items[menu->count].price = 5.00;
        menu->count++;
    }

    if (menu->count < MAX_ITEMS) {
        strcpy(menu->items[menu->count].name, "Cake");
        menu->items[menu->count].price = 3.50;
        menu->count++;
    }
}

void displayMenu(const Menu* menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("------------------\n");
}

void addOrderItem(Order* order, const Menu* menu, int itemIndex) {
    if (order->orderedCount < MAX_ITEMS && itemIndex >= 0 && itemIndex < menu->count) {
        order->orderedItems[order->orderedCount] = menu->items[itemIndex];
        order->orderedCount++;
        printf("%s has been added to your order.\n", menu->items[itemIndex].name);
    } else {
        printf("Could not add the item to the order.\n");
    }
}

void displayOrder(const Order* order) {
    if (order->orderedCount == 0) {
        printf("Your order is empty.\n");
        return;
    }

    printf("\n--- Your Order ---\n");
    float total = 0.0;
    for (int i = 0; i < order->orderedCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, order->orderedItems[i].name, order->orderedItems[i].price);
        total += order->orderedItems[i].price;
    }
    printf("------------------\n");
    printf("Total Amount: $%.2f\n", total);
}

void clearOrder(Order* order) {
    order->orderedCount = 0;
    printf("Your order has been cleared.\n");
}

int main() {
    Menu menu;
    Order order;
    order.orderedCount = 0;
    initializeMenu(&menu);
    
    int choice;
    do {
        displayMenu(&menu);
        
        printf("Enter the number of the item to add to your order (0 to finish, -1 to clear order): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Thank you for your order!\n");
            break;
        } else if (choice == -1) {
            clearOrder(&order);
        } else {
            addOrderItem(&order, &menu, choice - 1);
        }
        
        displayOrder(&order);
        
    } while (1);

    return 0;
}