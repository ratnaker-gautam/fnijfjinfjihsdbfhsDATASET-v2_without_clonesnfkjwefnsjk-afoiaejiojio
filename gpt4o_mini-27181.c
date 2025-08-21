//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char itemName[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Menu;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    MenuItem orderedItems[MAX_ITEMS];
    int orderedCount;
} Order;

void initializeMenu(Menu *menu) {
    menu->itemCount = 0;
    strncpy(menu->items[0].itemName, "Espresso", MAX_NAME_LENGTH);
    menu->items[0].price = 3.00;
    menu->itemCount++;

    strncpy(menu->items[1].itemName, "Cappuccino", MAX_NAME_LENGTH);
    menu->items[1].price = 4.00;
    menu->itemCount++;

    strncpy(menu->items[2].itemName, "Latte", MAX_NAME_LENGTH);
    menu->items[2].price = 4.50;
    menu->itemCount++;

    strncpy(menu->items[3].itemName, "Mocha", MAX_NAME_LENGTH);
    menu->items[3].price = 5.00;
    menu->itemCount++;

    strncpy(menu->items[4].itemName, "Frappe", MAX_NAME_LENGTH);
    menu->items[4].price = 5.50;
    menu->itemCount++;
}

void displayMenu(const Menu *menu) {
    printf("--------- Menu ---------\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].itemName, menu->items[i].price);
    }
    printf("------------------------\n");
}

void takeOrder(Menu *menu, Order *order) {
    printf("Enter customer name: ");
    fgets(order->customerName, MAX_NAME_LENGTH, stdin);
    order->customerName[strcspn(order->customerName, "\n")] = 0;  // Remove newline character

    order->orderedCount = 0;
    int choice = 0;
    while (1) {
        displayMenu(menu);
        printf("Select an item by number (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= menu->itemCount) {
            int quantity;
            printf("Enter quantity for %s: ", menu->items[choice - 1].itemName);
            scanf("%d", &quantity);

            order->orderedItems[order->orderedCount].quantity = quantity;
            order->orderedItems[order->orderedCount].price = menu->items[choice - 1].price;
            strncpy(order->orderedItems[order->orderedCount].itemName, menu->items[choice - 1].itemName, MAX_NAME_LENGTH);
            order->orderedCount++;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
}

void printInvoice(const Order *order) {
    float total = 0.0;
    printf("\n----- Invoice -----\n");
    printf("Customer: %s\n", order->customerName);
    for (int i = 0; i < order->orderedCount; i++) {
        printf("%s x%d - $%.2f\n", order->orderedItems[i].itemName, order->orderedItems[i].quantity,
               order->orderedItems[i].price * order->orderedItems[i].quantity);
        total += order->orderedItems[i].price * order->orderedItems[i].quantity;
    }
    printf("-------------------\n");
    printf("Total: $%.2f\n", total);
    printf("-------------------\n");
}

int main() {
    Menu menu;
    initializeMenu(&menu);

    Order order;
    takeOrder(&menu, &order);
    printInvoice(&order);
    
    return 0;
}