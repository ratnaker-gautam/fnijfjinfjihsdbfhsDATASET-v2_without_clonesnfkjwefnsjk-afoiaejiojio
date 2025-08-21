//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME 50

typedef struct {
    char name[MAX_NAME];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} CafeMenu;

void displayMenu(CafeMenu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->itemCount; i++) {
        MenuItem item = menu->items[i];
        printf("%d. %s - $%.2f\n", i + 1, item.name, item.price);
    }
    printf("------------------\n");
}

void initializeMenu(CafeMenu *menu) {
    menu->itemCount = 0;
    strcpy(menu->items[menu->itemCount].name, "Espresso");
    menu->items[menu->itemCount].price = 2.50;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Latte");
    menu->items[menu->itemCount].price = 3.00;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Capuccino");
    menu->items[menu->itemCount].price = 3.50;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Tea");
    menu->items[menu->itemCount].price = 2.00;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Sandwich");
    menu->items[menu->itemCount].price = 5.00;
    menu->itemCount++;
}

float calculateTotal(MenuItem orderedItems[], int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += orderedItems[i].price * orderedItems[i].quantity;
    }
    return total;
}

void generateBill(MenuItem orderedItems[], int count) {
    printf("\n--- Invoice ---\n");
    printf("%-20s %-10s %-10s\n", "Item", "Price", "Quantity");
    for (int i = 0; i < count; i++) {
        if (orderedItems[i].quantity > 0) {
            printf("%-20s $%-9.2f %-10d\n", orderedItems[i].name, orderedItems[i].price, orderedItems[i].quantity);
        }
    }
    printf("-----------------------------\n");
    printf("Total Amount: $%.2f\n", calculateTotal(orderedItems, count));
    printf("-----------------------------\n");
}

int main() {
    CafeMenu cafeMenu;
    initializeMenu(&cafeMenu);

    MenuItem orderedItems[MAX_ITEMS] = {0}; // To store ordered items
    int choice, quantity;

    while (1) {
        displayMenu(&cafeMenu);
        printf("Enter item number to order (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > cafeMenu.itemCount) {
            printf("Invalid item number. Please try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", cafeMenu.items[choice - 1].name);
        scanf("%d", &quantity);
        
        if (quantity < 0) {
            printf("Quantity cannot be negative. Please try again.\n");
            continue;
        }

        orderedItems[choice - 1].price = cafeMenu.items[choice - 1].price;
        strcpy(orderedItems[choice - 1].name, cafeMenu.items[choice - 1].name);
        orderedItems[choice - 1].quantity += quantity;
    }

    generateBill(orderedItems, cafeMenu.itemCount);
    return 0;
}