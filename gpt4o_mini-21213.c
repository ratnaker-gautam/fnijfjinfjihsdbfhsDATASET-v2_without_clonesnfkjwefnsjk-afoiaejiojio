//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

typedef struct {
    char customerName[50];
    int itemIndices[MAX_ITEMS];
    int quantities[MAX_ITEMS];
    int itemCount;
} Order;

void initializeMenu(Menu* menu) {
    menu->count = 0;
}

void addItemToMenu(Menu* menu, const char* name, float price) {
    if (menu->count < MAX_ITEMS) {
        strncpy(menu->items[menu->count].name, name, sizeof(menu->items[menu->count].name) - 1);
        menu->items[menu->count].price = price;
        menu->count++;
    }
}

void displayMenu(const Menu* menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("------------------\n");
}

void takeOrder(const Menu* menu, Order* order) {
    printf("Enter customer name: ");
    scanf("%s", order->customerName);
    order->itemCount = 0;

    int choice, quantity;

    while (1) {
        displayMenu(menu);
        printf("Select an item number (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) {
            break; 
        }

        if (choice < 1 || choice > menu->count) {
            printf("Invalid choice! Please select again.\n");
            continue;
        }
        
        printf("Enter quantity: ");
        scanf("%d", &quantity);
        
        order->itemIndices[order->itemCount] = choice - 1;
        order->quantities[order->itemCount] = quantity;
        order->itemCount++;
    }
}

void printBill(const Order* order, const Menu* menu) {
    float total = 0.0f;

    printf("\n--- Bill for %s ---\n", order->customerName);
    for (int i = 0; i < order->itemCount; i++) {
        int index = order->itemIndices[i];
        float itemTotal = menu->items[index].price * order->quantities[i];
        printf("%s x %d - $%.2f\n", menu->items[index].name, order->quantities[i], itemTotal);
        total += itemTotal;
    }
    printf("--------------------------\n");
    printf("Total Amount Due: $%.2f\n", total);
    printf("--------------------------\n");
}

int main() {
    Menu menu;
    Order order;
    
    initializeMenu(&menu);
    
    addItemToMenu(&menu, "Espresso", 2.50);
    addItemToMenu(&menu, "Cappuccino", 3.50);
    addItemToMenu(&menu, "Latte", 4.00);
    addItemToMenu(&menu, "Mocha", 4.50);
    addItemToMenu(&menu, "Tea", 2.00);
    addItemToMenu(&menu, "Sandwich", 5.00);
    addItemToMenu(&menu, "Salad", 4.50);
    addItemToMenu(&menu, "Cake", 3.00);
    addItemToMenu(&menu, "Pastry", 2.75);
    addItemToMenu(&menu, "Juice", 3.25);

    printf("Welcome to the Cafe Billing System!\n");

    while (1) {
        takeOrder(&menu, &order);
        printBill(&order, &menu);
        
        char choice;
        printf("Do you want to take another order? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y' && choice != 'Y') {
            break;
        }
    }

    printf("Thank you for visiting the Cafe!\n");
    return 0;
}