//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} Menu;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    MenuItem order[MAX_ITEMS];
    int orderCount;
} Order;

void initializeMenu(Menu *menu) {
    menu->itemCount = 0;

    // Sample menu items
    strcpy(menu->items[menu->itemCount].name, "Espresso");
    menu->items[menu->itemCount].price = 2.5;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Cappuccino");
    menu->items[menu->itemCount].price = 3.0;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Latte");
    menu->items[menu->itemCount].price = 3.5;
    menu->itemCount++;

    strcpy(menu->items[menu->itemCount].name, "Americano");
    menu->items[menu->itemCount].price = 2.0;
    menu->itemCount++;
}

void displayMenu(const Menu *menu) {
    printf("\nMENU:\n");
    for(int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("\n");
}

void takeOrder(Order *order, const Menu *menu) {
    printf("Enter customer name: ");
    scanf("%s", order->customerName);
    order->orderCount = 0;

    int choice;
    while(1) {
        displayMenu(menu);
        printf("Select an item by number to order (0 to finish): ");
        scanf("%d", &choice);

        if(choice == 0) {
            break;
        } else if(choice > 0 && choice <= menu->itemCount) {
            order->order[order->orderCount] = menu->items[choice - 1];
            order->orderCount++;
            printf("%s added to your order.\n", menu->items[choice - 1].name);
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
}

float calculateTotal(const Order *order) {
    float total = 0.0;
    for(int i = 0; i < order->orderCount; i++) {
        total += order->order[i].price;
    }
    return total;
}

void printBill(const Order *order) {
    printf("\nBILL FOR %s:\n", order->customerName);
    printf("------------------------------------------------\n");
    for(int i = 0; i < order->orderCount; i++) {
        printf("%s - $%.2f\n", order->order[i].name, order->order[i].price);
    }
    printf("------------------------------------------------\n");
    printf("Total: $%.2f\n", calculateTotal(order));
}

int main() {
    Menu menu;
    initializeMenu(&menu);

    Order order;
    takeOrder(&order, &menu);
    
    printBill(&order);
    
    return 0;
}