//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char name[30];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    char customerName[30];
    MenuItem orderedItems[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int orderCount;
} Order;

void initializeMenu(Menu *menu) {
    menu->count = 0;
    
    // Sample Menu Items
    strcpy(menu->items[menu->count].name, "Coffee");
    menu->items[menu->count].price = 2.50;
    menu->count++;

    strcpy(menu->items[menu->count].name, "Tea");
    menu->items[menu->count].price = 2.00;
    menu->count++;

    strcpy(menu->items[menu->count].name, "Sandwich");
    menu->items[menu->count].price = 5.00;
    menu->count++;

    strcpy(menu->items[menu->count].name, "Cake");
    menu->items[menu->count].price = 4.00;
    menu->count++;

    strcpy(menu->items[menu->count].name, "Juice");
    menu->items[menu->count].price = 3.00;
    menu->count++;
}

void displayMenu(const Menu *menu) {
    printf("\nAvailable Menu Items:\n");
    for(int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void placeOrder(Menu *menu, Order *order) {
    printf("Enter customer name: ");
    scanf("%s", order->customerName);
    order->orderCount = 0;

    int choice, quantity;
    while (1) {
        displayMenu(menu);
        printf("Choose an item to order (1 to %d) or 0 to finish: ", menu->count);
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice < 1 || choice > menu->count) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu->items[choice - 1].name);
        scanf("%d", &quantity);

        order->orderedItems[order->orderCount] = menu->items[choice - 1];
        order->quantities[order->orderCount] = quantity;
        order->orderCount++;
    }
}

float calculateTotal(const Order *order) {
    float total = 0.0;
    for (int i = 0; i < order->orderCount; i++) {
        total += order->orderedItems[i].price * order->quantities[i];
    }
    return total;
}

void printBill(const Order *order) {
    printf("\n----- Bill for %s -----\n", order->customerName);
    for (int i = 0; i < order->orderCount; i++) {
        printf("%s x %d = $%.2f\n", order->orderedItems[i].name, order->quantities[i], order->orderedItems[i].price * order->quantities[i]);
    }
    float total = calculateTotal(order);
    printf("-------------------------\n");
    printf("Total = $%.2f\n", total);
    printf("-------------------------\n");
}

int main() {
    Menu menu;
    Order order;
    
    initializeMenu(&menu);
    
    char continueOrdering;
    do {
        placeOrder(&menu, &order);
        printBill(&order);
        
        printf("Would you like to take another order? (Y/N): ");
        scanf(" %c", &continueOrdering);
    } while (continueOrdering == 'Y' || continueOrdering == 'y');
    
    printf("Thank you for using the Cafe Billing System!\n");
    
    return 0;
}