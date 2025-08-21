//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

void initializeMenu(Menu *menu) {
    menu->count = 0;
}

void addItemToMenu(Menu *menu, const char *name, float price) {
    if (menu->count >= MAX_ITEMS) {
        printf("Menu is full! Cannot add more items.\n");
        return;
    }
    strcpy(menu->items[menu->count].name, name);
    menu->items[menu->count].price = price;
    menu->items[menu->count].quantity = 0;
    menu->count++;
}

void displayMenu(const Menu *menu) {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("------------------\n");
}

float calculateTotal(const Menu *menu) {
    float total = 0;
    for (int i = 0; i < menu->count; i++) {
        total += menu->items[i].price * menu->items[i].quantity;
    }
    return total;
}

void takeOrder(Menu *menu) {
    int choice = 0;
    while (1) {
        displayMenu(menu);
        printf("Enter item number to order (0 to finish): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        }
        
        if (choice >= 1 && choice <= menu->count) {
            printf("Enter quantity: ");
            scanf("%d", &menu->items[choice - 1].quantity);
        } else {
            printf("Invalid selection. Please try again.\n");
        }
    }
}

void printBill(const Menu *menu) {
    float total = calculateTotal(menu);
    printf("\n--- Your Bill ---\n");
    for (int i = 0; i < menu->count; i++) {
        if (menu->items[i].quantity > 0) {
            printf("%s x %d = $%.2f\n", menu->items[i].name, menu->items[i].quantity,
                   menu->items[i].price * menu->items[i].quantity);
        }
    }
    printf("------------------\n");
    printf("Total: $%.2f\n", total);
}

void clearOrder(Menu *menu) {
    for (int i = 0; i < menu->count; i++) {
        menu->items[i].quantity = 0;
    }
}

// Main Function
int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);

    addItemToMenu(&cafeMenu, "Coffee", 2.50);
    addItemToMenu(&cafeMenu, "Tea", 2.00);
    addItemToMenu(&cafeMenu, "Sandwich", 5.00);
    addItemToMenu(&cafeMenu, "Burger", 7.00);
    addItemToMenu(&cafeMenu, "Pasta", 8.00);
    addItemToMenu(&cafeMenu, "Salad", 4.50);
    
    printf("Welcome to the Cafe!\n");
    
    takeOrder(&cafeMenu);
    
    printBill(&cafeMenu);
    
    clearOrder(&cafeMenu);
    printf("Thank you for visiting us!\n");

    return 0;
}