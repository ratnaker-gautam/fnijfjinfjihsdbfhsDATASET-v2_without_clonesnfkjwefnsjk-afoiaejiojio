//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: careful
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
} Menu;

void initializeMenu(Menu *menu) {
    menu->itemCount = 0;
}

void addMenuItem(Menu *menu, const char *name, float price) {
    if (menu->itemCount < MAX_ITEMS) {
        strcpy(menu->items[menu->itemCount].name, name);
        menu->items[menu->itemCount].price = price;
        menu->items[menu->itemCount].quantity = 0;
        menu->itemCount++;
    } else {
        printf("Menu is full! Cannot add more items.\n");
    }
}

void displayMenu(Menu *menu) {
    printf("\nCafe Menu:\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void takeOrder(Menu *menu) {
    int choice, quantity;
    char continueOrder;

    do {
        displayMenu(menu);
        printf("Select the item number to order: ");
        scanf("%d", &choice);
        if (choice < 1 || choice > menu->itemCount) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }
        printf("Enter quantity: ");
        scanf("%d", &quantity);
        menu->items[choice - 1].quantity += quantity;

        printf("Would you like to order anything else? (y/n): ");
        scanf(" %c", &continueOrder);
    } while (continueOrder == 'y' || continueOrder == 'Y');
}

void printBill(Menu *menu) {
    float total = 0.0;

    printf("\nYour Bill:\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < menu->itemCount; i++) {
        if (menu->items[i].quantity > 0) {
            float itemTotal = menu->items[i].price * menu->items[i].quantity;
            printf("%s (x%d) - $%.2f\n", menu->items[i].name, menu->items[i].quantity, itemTotal);
            total += itemTotal;
        }
    }

    printf("--------------------------------------------------\n");
    printf("Total Amount Due: $%.2f\n", total);
    printf("Thank you for your visit!\n");
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);

    // Adding some items to the cafe menu
    addMenuItem(&cafeMenu, "Coffee", 2.50);
    addMenuItem(&cafeMenu, "Tea", 2.00);
    addMenuItem(&cafeMenu, "Sandwich", 5.00);
    addMenuItem(&cafeMenu, "Salad", 4.50);
    addMenuItem(&cafeMenu, "Cake", 3.00);
    
    printf("Welcome to the Cafe Billing System!\n");
    printf("Please place your order.\n\n");

    takeOrder(&cafeMenu);
    printBill(&cafeMenu);

    return 0;
}