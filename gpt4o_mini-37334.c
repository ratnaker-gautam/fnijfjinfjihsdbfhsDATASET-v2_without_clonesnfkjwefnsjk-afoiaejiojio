//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} CafeMenu;

void initializeMenu(CafeMenu *menu) {
    menu->itemCount = 0;
}

void addItemToMenu(CafeMenu *menu, int id, const char *name, float price) {
    if (menu->itemCount < MAX_ITEMS) {
        menu->items[menu->itemCount].id = id;
        strncpy(menu->items[menu->itemCount].name, name, MAX_NAME_LENGTH);
        menu->items[menu->itemCount].price = price;
        menu->items[menu->itemCount].quantity = 0; // Default quantity
        menu->itemCount++;
    } else {
        printf("Menu is full! Cannot add more items.\n");
    }
}

void displayMenu(const CafeMenu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("ID: %d | Name: %-20s | Price: $%.2f\n", 
               menu->items[i].id, menu->items[i].name, menu->items[i].price);
    }
    printf("-------------------\n");
}

void takeOrder(const CafeMenu *menu) {
    int itemId, quantity;
    float total = 0.0f;

    while (1) {
        printf("Enter item ID to order (0 to finish): ");
        scanf("%d", &itemId);
        if (itemId == 0) break;

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        int found = 0;
        for (int i = 0; i < menu->itemCount; i++) {
            if (menu->items[i].id == itemId) {
                if (quantity > 0) {
                    total += menu->items[i].price * quantity;
                    printf("Added %d x %s to your order.\n", quantity, menu->items[i].name);
                } else {
                    printf("Invalid quantity!\n");
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("Item not found! Please enter a valid item ID.\n");
        }
    }

    printf("\nTotal amount due: $%.2f\n", total);
}

void printReceipt(const CafeMenu *menu) {
    printf("\n--- Receipt ---\n");
    printf("Itemized Bill:\n");
    // This would require additional structure to keep track of the order details
    // Just displaying the menu for demonstrative purposes
    for (int i = 0; i < menu->itemCount; i++) {
        printf("Name: %-20s | Price: $%.2f\n", 
               menu->items[i].name, menu->items[i].price);
    }
    printf("-------------------\n");
}

int main() {
    CafeMenu menu;
    initializeMenu(&menu);

    addItemToMenu(&menu, 1, "Espresso", 2.50);
    addItemToMenu(&menu, 2, "Cappuccino", 3.50);
    addItemToMenu(&menu, 3, "Latte", 3.00);
    addItemToMenu(&menu, 4, "Mocha", 4.00);
    addItemToMenu(&menu, 5, "Tea", 2.00);

    displayMenu(&menu);
    takeOrder(&menu);
    printReceipt(&menu);

    return 0;
}