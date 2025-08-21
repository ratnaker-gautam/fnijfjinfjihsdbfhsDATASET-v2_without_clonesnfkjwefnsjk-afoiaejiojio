//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Menu;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    int tableNumber;
    MenuItem orderedItems[MAX_ITEMS];
    int orderedCount;
} Order;

void initializeMenu(Menu *menu) {
    strcpy(menu->items[0].name, "Espresso");
    menu->items[0].price = 2.50;
    menu->items[0].quantity = 10;

    strcpy(menu->items[1].name, "Cappuccino");
    menu->items[1].price = 3.00;
    menu->items[1].quantity = 10;

    strcpy(menu->items[2].name, "Latte");
    menu->items[2].price = 3.50;
    menu->items[2].quantity = 10;

    strcpy(menu->items[3].name, "Tea");
    menu->items[3].price = 1.50;
    menu->items[3].quantity = 10;

    strcpy(menu->items[4].name, "Sandwich");
    menu->items[4].price = 4.00;
    menu->items[4].quantity = 10;

    menu->itemCount = 5;
}

void displayMenu(Menu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f (Available: %d)\n", 
                i + 1, menu->items[i].name, 
                menu->items[i].price, 
                menu->items[i].quantity);
    }
}

void takeOrder(Menu *menu, Order *order) {
    int choice, quantity;

    printf("Enter customer name: ");
    scanf("%s", order->customerName);
    printf("Enter table number: ");
    scanf("%d", &order->tableNumber);
    order->orderedCount = 0;

    while (1) {
        displayMenu(menu);
        printf("Select item (1 to %d) or 0 to finish: ", menu->itemCount);
        scanf("%d", &choice);

        if (choice == 0) break;

        if (choice < 1 || choice > menu->itemCount) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu->items[choice - 1].name);
        scanf("%d", &quantity);

        if (quantity > menu->items[choice - 1].quantity) {
            printf("Not enough items available. Try again.\n");
            continue;
        }

        order->orderedItems[order->orderedCount] = menu->items[choice - 1];
        order->orderedItems[order->orderedCount].quantity = quantity;
        order->orderedCount++;

        menu->items[choice - 1].quantity -= quantity;
        printf("Added %d x %s to your order.\n", quantity, menu->items[choice - 1].name);
    }
}

void printBill(Order *order) {
    printf("\n--- Bill for %s at Table %d ---\n", order->customerName, order->tableNumber);
    float total = 0.0;

    for (int i = 0; i < order->orderedCount; i++) {
        float itemTotal = order->orderedItems[i].price * order->orderedItems[i].quantity;
        printf("%d x %s = $%.2f\n", 
               order->orderedItems[i].quantity, 
               order->orderedItems[i].name, 
               itemTotal);
        total += itemTotal;
    }

    printf("--------------------------\n");
    printf("Total Amount Due: $%.2f\n", total);
}

int main() {
    Menu cafeMenu;
    Order currentOrder;
    
    initializeMenu(&cafeMenu);
    
    printf("Welcome to the Cafe Billing System!\n");
    takeOrder(&cafeMenu, &currentOrder);
    printBill(&currentOrder);
    
    return 0;
}