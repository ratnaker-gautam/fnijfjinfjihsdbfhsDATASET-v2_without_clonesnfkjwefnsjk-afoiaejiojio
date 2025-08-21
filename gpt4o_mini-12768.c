//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define ITEM_NAME_LENGTH 30

typedef struct {
    char name[ITEM_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int menuCount = 0;

void addMenuItem(const char* name, float price) {
    if (menuCount < MAX_ITEMS) {
        strncpy(menu[menuCount].name, name, ITEM_NAME_LENGTH);
        menu[menuCount].price = price;
        menu[menuCount].quantity = 0;
        menuCount++;
    } else {
        printf("Menu is full! Cannot add more items.\n");
    }
}

void showMenu() {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("-------------------\n");
}

void addItemToBill(int itemIndex, int quantity) {
    if (itemIndex < 0 || itemIndex >= menuCount) {
        printf("Invalid item index!\n");
        return;
    }
    if (quantity <= 0) {
        printf("Quantity must be greater than zero!\n");
        return;
    }
    menu[itemIndex].quantity += quantity;
}

void generateBill() {
    float total = 0.0;
    printf("\n--- Your Bill ---\n");
    for (int i = 0; i < menuCount; i++) {
        if (menu[i].quantity > 0) {
            float itemTotal = menu[i].price * menu[i].quantity;
            printf("%s x%d - $%.2f\n", menu[i].name, menu[i].quantity, itemTotal);
            total += itemTotal;
        }
    }
    printf("Total: $%.2f\n", total);
    printf("-------------------\n");
}

int main() {
    int choice, quantity;

    // Sample menu items
    addMenuItem("Latte", 2.50);
    addMenuItem("Espresso", 3.00);
    addMenuItem("Cappuccino", 3.50);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Cake", 4.00);

    do {
        showMenu();
        printf("Select item number to add to your bill (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }

        printf("Enter quantity: ");
        scanf("%d", &quantity);
        addItemToBill(choice - 1, quantity);
    } while (choice != 0);

    generateBill();
    return 0;
}