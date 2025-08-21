//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} CafeMenu;

typedef struct {
    MenuItem order[MAX_ITEMS];
    int itemCount;
} CustomerOrder;

void initializeMenu(CafeMenu *menu) {
    strcpy(menu->items[0].name, "Coffee");
    menu->items[0].price = 2.50;
    
    strcpy(menu->items[1].name, "Tea");
    menu->items[1].price = 1.75;
    
    strcpy(menu->items[2].name, "Sandwich");
    menu->items[2].price = 3.50;
    
    strcpy(menu->items[3].name, "Cake");
    menu->items[3].price = 4.00;
    
    menu->itemCount = 4;
}

void displayMenu(const CafeMenu *menu) {
    printf("Cafe Menu:\n");
    for(int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("\n");
}

void addItemToOrder(CustomerOrder *order, const CafeMenu *menu, int itemIndex, int quantity) {
    if (itemIndex < 0 || itemIndex >= menu->itemCount || quantity <= 0) {
        printf("Invalid item or quantity!\n");
        return;
    }

    order->order[order->itemCount] = menu->items[itemIndex];
    order->order[order->itemCount].quantity = quantity;
    order->itemCount++;
}

float calculateTotal(const CustomerOrder *order) {
    float total = 0;
    for(int i = 0; i < order->itemCount; i++) {
        total += order->order[i].price * order->order[i].quantity;
    }
    return total;
}

void displayOrder(const CustomerOrder *order) {
    printf("Your Order:\n");
    for(int i = 0; i < order->itemCount; i++) {
        printf("%d x %s - $%.2f\n", order->order[i].quantity, order->order[i].name, order->order[i].price * order->order[i].quantity);
    }
    printf("Total: $%.2f\n", calculateTotal(order));
}

int main() {
    CafeMenu menu;
    CustomerOrder order;
    order.itemCount = 0;

    initializeMenu(&menu);
    displayMenu(&menu);

    int choice, quantity;
    while (1) {
        printf("Enter the item number to add to your order (0 to finish): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        }

        printf("Enter the quantity: ");
        scanf("%d", &quantity);
        
        addItemToOrder(&order, &menu, choice - 1, quantity);
    }

    displayOrder(&order);
    
    printf("Thank you for visiting!\n");
    return 0;
}