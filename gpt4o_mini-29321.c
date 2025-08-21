//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char itemName[30];
    float itemPrice;
} MenuItem;

typedef struct {
    MenuItem menu[MAX_ITEMS];
    int itemCount;
} CafeMenu;

typedef struct {
    char customerName[50];
    char date[20];
    MenuItem orderedItems[MAX_ITEMS];
    int orderCount;
} Order;

void initializeMenu(CafeMenu *menu) {
    menu->itemCount = 3;

    strcpy(menu->menu[0].itemName, "Romantic Berry Mocktail");
    menu->menu[0].itemPrice = 5.50;

    strcpy(menu->menu[1].itemName, "Choco Lava Cake");
    menu->menu[1].itemPrice = 7.00;

    strcpy(menu->menu[2].itemName, "Coffee for Two");
    menu->menu[2].itemPrice = 3.50;
}

void displayMenu(CafeMenu *menu) {
    printf("Welcome to Enchanted Cafe!\n");
    printf("Here is our delightful menu:\n\n");
    
    for (int i = 0; i < menu->itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->menu[i].itemName, menu->menu[i].itemPrice);
    }
}

void takeOrder(CafeMenu *menu, Order *order) {
    printf("\nDear, what lovely treats shall we order today, %s?\n", order->customerName);
    printf("Please select the items by entering the number (0 to finish):\n");

    int choice;
    order->orderCount = 0;
    while (1) {
        printf("Your choice: ");
        scanf("%d", &choice);
        
        if (choice == 0) break;
        if (choice > 0 && choice <= menu->itemCount) {
            order->orderedItems[order->orderCount++] = menu->menu[choice - 1];
            printf("Ah, the perfect choice! Added %s to your order.\n", menu->menu[choice - 1].itemName);
        } else {
            printf("Oh darling, that choice is not on the menu. Try again!\n");
        }
    }
}

void printBill(Order *order) {
    float total = 0.0;

    printf("\n------- Your Dreamy Bill -------\n");
    printf("Customer Name: %s\n", order->customerName);
    printf("Date: %s\n", order->date);
    
    for (int i = 0; i < order->orderCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, order->orderedItems[i].itemName, order->orderedItems[i].itemPrice);
        total += order->orderedItems[i].itemPrice;
    }
    
    printf("--------------------------------\n");
    printf("Total Amount: $%.2f\n", total);
    printf("Thank you for visiting our cafe of love, we hope to see you again soon!\n");
    printf("--------------------------------\n");
}

int main() {
    CafeMenu menu;
    Order order;

    initializeMenu(&menu);
    
    printf("Please enter your name, lovely guest: ");
    fgets(order.customerName, sizeof(order.customerName), stdin);
    order.customerName[strcspn(order.customerName, "\n")] = 0; // Remove newline

    printf("What a radiant day! Please enter today's date (DD-MM-YYYY): ");
    fgets(order.date, sizeof(order.date), stdin);
    order.date[strcspn(order.date, "\n")] = 0; // Remove newline
    
    displayMenu(&menu);
    takeOrder(&menu, &order);
    printBill(&order);

    return 0;
}