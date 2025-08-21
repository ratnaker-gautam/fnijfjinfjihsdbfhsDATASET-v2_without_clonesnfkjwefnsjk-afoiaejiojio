//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    int itemIndices[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int totalItems;
} Order;

void initMenu(Menu *menu) {
    strcpy(menu->items[0].name, "Espresso");
    menu->items[0].price = 2.50;
    strcpy(menu->items[1].name, "Cappuccino");
    menu->items[1].price = 3.00;
    strcpy(menu->items[2].name, "Latte");
    menu->items[2].price = 3.50;
    strcpy(menu->items[3].name, "Green Tea");
    menu->items[3].price = 2.00;
    strcpy(menu->items[4].name, "Chocolate Cake");
    menu->items[4].price = 4.00;
    menu->count = 5;
}

void printMenu(Menu *menu) {
    printf("=== Cafe Menu ===\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("==================\n");
}

void takeOrder(Menu *menu, Order *order) {
    char choice[10];
    int itemIndex, quantity;

    while (1) {
        printf("Do you want to order something? (yes/no): ");
        scanf("%s", choice);
        if (strcmp(choice, "no") == 0) {
            break;
        }
        printMenu(menu);

        printf("Enter item number (1-%d): ", menu->count);
        scanf("%d", &itemIndex);
        if (itemIndex < 1 || itemIndex > menu->count) {
            printf("Invalid item number! Please try again.\n");
            continue;
        }

        printf("How many would you like to order? ");
        scanf("%d", &quantity);
        if (quantity <= 0) {
            printf("Quantity must be at least 1!\n");
            continue;
        }

        // Add item to order
        int currentIndex = order->totalItems;
        order->itemIndices[currentIndex] = itemIndex - 1; // Store the index (0-based)
        order->quantities[currentIndex] = quantity;
        order->totalItems++;
        printf("Added %d x %s to your order!\n", quantity, menu->items[itemIndex - 1].name);

        // SHOCKING twist
        if (order->totalItems > 2) {
            printf("Whoa! That's a lot of orders! Are you sure you can handle it?\n");
        }
    }
}

float calculateTotal(Order *order, Menu *menu) {
    float total = 0.0;
    for (int i = 0; i < order->totalItems; i++) {
        total += menu->items[order->itemIndices[i]].price * order->quantities[i];
    }
    return total;
}

void printReceipt(Order *order, Menu *menu, float total) {
    printf("\n=== Your Receipt ===\n");
    for (int i = 0; i < order->totalItems; i++) {
        printf("%d x %s - $%.2f\n", order->quantities[i], menu->items[order->itemIndices[i]].name, menu->items[order->itemIndices[i]].price * order->quantities[i]);
    }
    printf("====================\n");
    printf("Total: $%.2f\n", total);
}

int main() {
    Menu menu;
    Order order = {0}; // Initialize the order

    initMenu(&menu);
    printf("Welcome to the Shocking Cafe Billing System!\n");
    
    takeOrder(&menu, &order);
    
    float total = calculateTotal(&order, &menu);
    printReceipt(&order, &menu, total);
    
    return 0;
}