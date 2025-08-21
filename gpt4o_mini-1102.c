//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    int itemIndices[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int orderCount;
} Order;

void initializeMenu(Menu *menu) {
    menu->count = 0;

    strcpy(menu->items[menu->count].name, "Espresso");
    menu->items[menu->count].price = 2.5;
    menu->count++;

    strcpy(menu->items[menu->count].name, "Cappuccino");
    menu->items[menu->count].price = 3.0;
    menu->count++;

    strcpy(menu->items[menu->count].name, "Latte");
    menu->items[menu->count].price = 3.5;
    menu->count++;

    strcpy(menu->items[menu->count].name, "Mocha");
    menu->items[menu->count].price = 4.0;
    menu->count++;

    strcpy(menu->items[menu->count].name, "Tea");
    menu->items[menu->count].price = 1.5;
    menu->count++;

    strcpy(menu->items[menu->count].name, "Croissant");
    menu->items[menu->count].price = 2.0;
    menu->count++;
}

void displayMenu(Menu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void takeOrder(Menu *menu, Order *order) {
    int itemIndex, quantity;

    printf("Enter the number of items you want to order (0 to finish): ");
    while (1) {
        scanf("%d", &itemIndex);
        if (itemIndex == 0) break;

        if (itemIndex < 1 || itemIndex > menu->count) {
            printf("Invalid item number. Please try again: ");
            continue;
        }

        printf("Enter quantity for %s: ", menu->items[itemIndex - 1].name);
        scanf("%d", &quantity);

        order->itemIndices[order->orderCount] = itemIndex - 1;
        order->quantities[order->orderCount] = quantity;
        order->orderCount++;
    }
}

float calculateTotal(Menu *menu, Order *order) {
    float total = 0;
    for (int i = 0; i < order->orderCount; i++) {
        total += menu->items[order->itemIndices[i]].price * order->quantities[i];
    }
    return total;
}

void printBill(Menu *menu, Order *order) {
    printf("\n--- Your Bill ---\n");
    for (int i = 0; i < order->orderCount; i++) {
        printf("%s x %d = $%.2f\n",
               menu->items[order->itemIndices[i]].name,
               order->quantities[i],
               menu->items[order->itemIndices[i]].price * order->quantities[i]);
    }
    float total = calculateTotal(menu, order);
    printf("Total: $%.2f\n", total);
}

int main() {
    Menu cafeMenu;
    Order customerOrder = {.orderCount = 0};

    initializeMenu(&cafeMenu);
    
    int choice;

    while (1) {
        printf("\n--- Cafe Billing System ---\n");
        printf("1. Display Menu\n");
        printf("2. Place Order\n");
        printf("3. Print Bill\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayMenu(&cafeMenu);
                break;
            case 2:
                takeOrder(&cafeMenu, &customerOrder);
                break;
            case 3:
                printBill(&cafeMenu, &customerOrder);
                break;
            case 4:
                printf("Thank you for visiting our cafe!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}