//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Menu;

typedef struct {
    char itemName[MAX_NAME_LENGTH];
    int quantity;
} OrderItem;

typedef struct {
    OrderItem orderItems[MAX_ITEMS];
    int itemCount;
} Order;

void initializeMenu(Menu *menu) {
    // Initializing some menu items
    strcpy(menu->items[0].name, "Espresso");
    menu->items[0].price = 2.50;
    strcpy(menu->items[1].name, "Cappuccino");
    menu->items[1].price = 3.50;
    strcpy(menu->items[2].name, "Latte");
    menu->items[2].price = 3.00;
    strcpy(menu->items[3].name, "Black Coffee");
    menu->items[3].price = 2.00;
    strcpy(menu->items[4].name, "Croissant");
    menu->items[4].price = 1.50;
    
    menu->itemCount = 5; // Total items initialized
}

void displayMenu(Menu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void takeOrder(Menu *menu, Order *order) {
    int choice;
    printf("\nEnter the number of the item you want to order (0 to finish): ");
    while (1) {
        scanf("%d", &choice);
        if (choice == 0) {
            break; // finish ordering
        } else if (choice > 0 && choice <= menu->itemCount) {
            int quantity;
            printf("Enter quantity for %s: ", menu->items[choice - 1].name);
            scanf("%d", &quantity);
            // Add to order
            strcpy(order->orderItems[order->itemCount].itemName, menu->items[choice - 1].name);
            order->orderItems[order->itemCount].quantity = quantity;
            order->itemCount++;
            printf("Added %d x %s to your order.\n", quantity, menu->items[choice - 1].name);
        } else {
            printf("Invalid choice, please select again.\n");
        }
        printf("\nEnter next item number (0 to finish): ");
    }
}

float calculateTotal(Order *order, Menu *menu) {
    float total = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        for (int j = 0; j < menu->itemCount; j++) {
            if (strcmp(order->orderItems[i].itemName, menu->items[j].name) == 0) {
                total += menu->items[j].price * order->orderItems[i].quantity;
                break;
            }
        }
    }
    return total;
}

void printReceipt(Order *order, Menu *menu) {
    printf("\n--- Receipt ---\n");
    for (int i = 0; i < order->itemCount; i++) {
        for (int j = 0; j < menu->itemCount; j++) {
            if (strcmp(order->orderItems[i].itemName, menu->items[j].name) == 0) {
                printf("%s x %d: $%.2f\n", order->orderItems[i].itemName, order->orderItems[i].quantity,
                       menu->items[j].price * order->orderItems[i].quantity);
                break;
            }
        }
    }
    float total = calculateTotal(order, menu);
    printf("Total: $%.2f\n", total);
}

int main() {
    Menu menu;
    Order order;
    order.itemCount = 0; // Initialize order item count
    initializeMenu(&menu);
    
    int keepOrdering = 1;
    while (keepOrdering) {
        displayMenu(&menu);
        takeOrder(&menu, &order);
        printf("Do you want to finalize your order? (1 for Yes, 0 for No): ");
        scanf("%d", &keepOrdering);
    }
    
    if (order.itemCount > 0) {
        printReceipt(&order, &menu);
    } else {
        printf("No items ordered.\n");
    }
    
    return 0;
}