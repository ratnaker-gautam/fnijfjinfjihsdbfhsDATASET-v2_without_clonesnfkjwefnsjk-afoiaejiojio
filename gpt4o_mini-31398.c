//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define ITEM_NAME_LENGTH 30

typedef struct {
    char name[ITEM_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    int itemIndices[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int count;
} Order;

void initializeMenu(Menu *menu) {
    strcpy(menu->items[0].name, "Espresso");
    menu->items[0].price = 2.50;
    strcpy(menu->items[1].name, "Cappuccino");
    menu->items[1].price = 3.00;
    strcpy(menu->items[2].name, "Latte");
    menu->items[2].price = 3.50;
    strcpy(menu->items[3].name, "Tea");
    menu->items[3].price = 1.50;
    strcpy(menu->items[4].name, "Sandwich");
    menu->items[4].price = 5.00;
    strcpy(menu->items[5].name, "Cake");
    menu->items[5].price = 4.00;

    menu->count = 6;
}

void displayMenu(Menu *menu) {
    printf("\n== Cafe Menu ==\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("=================\n");
}

void addItemToOrder(Order *order, int itemIndex, int quantity) {
    order->itemIndices[order->count] = itemIndex;
    order->quantities[order->count] = quantity;
    order->count++;
}

float calculateTotal(Menu *menu, Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->count; i++) {
        total += menu->items[order->itemIndices[i]].price * order->quantities[i];
    }
    return total;
}

void printBill(Menu *menu, Order *order) {
    printf("\n== Your Bill ==\n");
    for (int i = 0; i < order->count; i++) {
        int itemIndex = order->itemIndices[i];
        printf("%s x%d - $%.2f\n", menu->items[itemIndex].name, order->quantities[i],
               menu->items[itemIndex].price * order->quantities[i]);
    }
    float total = calculateTotal(menu, order);
    printf("-----------------\n");
    printf("Total: $%.2f\n", total);
    if (total > 20) {
        printf("You qualify for a 10%% discount!\n");
        total *= 0.9; // apply discount
    }
    printf("Total after discount: $%.2f\n", total);
    printf("=================\n");
}

int main() {
    Menu menu;
    Order order;
    order.count = 0;
    
    initializeMenu(&menu);
    displayMenu(&menu);
    
    int choice, quantity;

    while (1) {
        printf("Enter the item number to order (0 to finish): ");
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
        
        if (choice < 1 || choice > menu.count) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }
        
        printf("Enter the quantity of %s: ", menu.items[choice - 1].name);
        scanf("%d", &quantity);
        
        if (quantity <= 0) {
            printf("Quantity must be greater than zero. Try again.\n");
            continue;
        }

        addItemToOrder(&order, choice - 1, quantity);
        printf("Added %d x %s to your order.\n", quantity, menu.items[choice - 1].name);
    }
    
    if (order.count > 0) {
        printBill(&menu, &order);
    } else {
        printf("No items ordered.\n");
    }
    
    return 0;
}