//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int itemCount;
} CafeMenu;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    int order[MAX_ITEMS];
    int orderCount;
} CustomerOrder;

void initializeMenu(CafeMenu *menu) {
    strcpy(menu->items[0].name, "Coffee");
    menu->items[0].price = 2.5;
    menu->items[0].quantity = 100;

    strcpy(menu->items[1].name, "Tea");
    menu->items[1].price = 2.0;
    menu->items[1].quantity = 100;

    strcpy(menu->items[2].name, "Sandwich");
    menu->items[2].price = 5.0;
    menu->items[2].quantity = 50;

    strcpy(menu->items[3].name, "Pastry");
    menu->items[3].price = 3.0;
    menu->items[3].quantity = 75;

    menu->itemCount = 4;
}

void displayMenu(CafeMenu *menu) {
    printf("\nCafe Menu:\n");
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f (Available: %d)\n", 
                i + 1, menu->items[i].name, menu->items[i].price, menu->items[i].quantity);
    }
    printf("\n");
}

void takeOrder(CafeMenu *menu, CustomerOrder *order) {
    char moreItems;
    do {
        int choice, quantity;
        displayMenu(menu);
        printf("Select an item number to order (1-%d): ", menu->itemCount);
        scanf("%d", &choice);
        if (choice < 1 || choice > menu->itemCount) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }
        printf("Enter quantity: ");
        scanf("%d", &quantity);
        if (quantity > menu->items[choice - 1].quantity) {
            printf("Sorry, we don't have enough of that item in stock!\n");
            continue;
        }

        order->order[order->orderCount] = choice - 1;
        order->orderCount++;
        menu->items[choice - 1].quantity -= quantity;

        printf("\nWould you like to order more items? (y/n): ");
        scanf(" %c", &moreItems);
    } while (moreItems == 'y' || moreItems == 'Y');
}

float calculateTotal(CafeMenu *menu, CustomerOrder *order) {
    float total = 0.0;
    for (int i = 0; i < order->orderCount; i++) {
        int itemIndex = order->order[i];
        total += menu->items[itemIndex].price;
    }
    return total;
}

void printBill(CustomerOrder *order, CafeMenu *menu, float total) {
    printf("\nCustomer Bill for %s:\n", order->customerName);
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < order->orderCount; i++) {
        int itemIndex = order->order[i];
        printf("%s - $%.2f\n", menu->items[itemIndex].name, menu->items[itemIndex].price);
    }
    printf("-----------------------------------------------------\n");
    printf("Total Amount: $%.2f\n", total);
}

int main() {
    CafeMenu menu;
    CustomerOrder order;

    initializeMenu(&menu);
    
    printf("Enter your name: ");
    scanf("%s", order.customerName);
    order.orderCount = 0;

    takeOrder(&menu, &order);
    float total = calculateTotal(&menu, &order);
    printBill(&order, &menu, total);

    return 0;
}