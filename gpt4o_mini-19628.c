//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Dennis Ritchie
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
    int count;
} Menu;

typedef struct {
    char customerName[MAX_NAME_LENGTH];
    MenuItem orderedItems[MAX_ITEMS];
    int orderCount;
} Order;

Menu menu;

void initializeMenu() {
    strcpy(menu.items[0].name, "Coffee");
    menu.items[0].price = 2.5;

    strcpy(menu.items[1].name, "Tea");
    menu.items[1].price = 1.5;

    strcpy(menu.items[2].name, "Sandwich");
    menu.items[2].price = 3.0;

    strcpy(menu.items[3].name, "Pastry");
    menu.items[3].price = 2.0;

    menu.count = 4; // Total items in the menu
}

void displayMenu() {
    printf("====== Cafe Menu ======\n");
    for (int i = 0; i < menu.count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu.items[i].name, menu.items[i].price);
    }
    printf("=======================\n");
}

void takeOrder(Order *order) {
    printf("Enter customer name: ");
    scanf("%s", order->customerName);
    
    int choice;
    order->orderCount = 0;

    while (1) {
        displayMenu();
        printf("Select an item number to order (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= menu.count) {
            order->orderedItems[order->orderCount++] = menu.items[choice - 1];
            printf("Added %s to the order.\n", menu.items[choice - 1].name);
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
}

void generateBill(Order *order) {
    float total = 0.0;
    printf("\n======= Invoice =======\n");
    printf("Customer Name: %s\n", order->customerName);
    for (int i = 0; i < order->orderCount; i++) {
        printf("%s - $%.2f\n", order->orderedItems[i].name, order->orderedItems[i].price);
        total += order->orderedItems[i].price;
    }
    printf("=======================\n");
    printf("Total Amount: $%.2f\n", total);
    printf("=======================\n");
}

int main() {
    Order order;
    initializeMenu();
    
    takeOrder(&order);
    generateBill(&order);

    return 0;
}