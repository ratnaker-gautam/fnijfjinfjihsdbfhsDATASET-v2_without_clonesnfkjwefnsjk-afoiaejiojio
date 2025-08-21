//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char itemName[MAX_NAME_LENGTH];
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

void addItem(CafeMenu *menu, const char *name, float price) {
    if (menu->itemCount < MAX_ITEMS) {
        strcpy(menu->items[menu->itemCount].itemName, name);
        menu->items[menu->itemCount].price = price;
        menu->items[menu->itemCount].quantity = 0; // Initialize quantity to 0
        menu->itemCount++;
    } else {
        printf("Menu is full, cannot add more items.\n");
    }
}

void displayMenu(const CafeMenu *menu) {
    printf("\n----- Cafe Menu -----\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].itemName, menu->items[i].price);
    }
    printf("---------------------\n");
}

void takeOrder(CafeMenu *menu) {
    int choice, quantity;
    char moreOrder;

    do {
        displayMenu(menu);
        printf("Select item number to order: ");
        scanf("%d", &choice);
        
        if (choice < 1 || choice > menu->itemCount) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu->items[choice - 1].itemName);
        scanf("%d", &quantity);
        
        if (quantity > 0) {
            menu->items[choice - 1].quantity += quantity;
            printf("Added %d x %s to your order.\n", quantity, menu->items[choice - 1].itemName);
        } else {
            printf("Quantity must be positive\n");
        }

        printf("Would you like to order another item? (y/n): ");
        scanf(" %c", &moreOrder);
    } while (moreOrder == 'y' || moreOrder == 'Y');
}

void printBill(const CafeMenu *menu) {
    float total = 0.0;

    printf("\n----- Your Bill -----\n");
    for (int i = 0; i < menu->itemCount; i++) {
        if (menu->items[i].quantity > 0) {
            float itemTotal = menu->items[i].price * menu->items[i].quantity;
            printf("%s (x%d): $%.2f\n", menu->items[i].itemName, menu->items[i].quantity, itemTotal);
            total += itemTotal;
        }
    }
    printf("---------------------\n");
    printf("Total Amount: $%.2f\n", total);
    printf("---------------------\n");
}

int main() {
    CafeMenu menu;

    initializeMenu(&menu);
    addItem(&menu, "Espresso", 3.00);
    addItem(&menu, "Cappuccino", 4.50);
    addItem(&menu, "Latte", 4.00);
    addItem(&menu, "Mocha", 5.00);
    addItem(&menu, "Tea", 2.50);
    addItem(&menu, "Sandwich", 6.00);
    addItem(&menu, "Cake", 3.50);

    takeOrder(&menu);
    printBill(&menu);

    return 0;
}