//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

// Structure to hold the item details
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
    strcpy(menu->items[menu->count].name, "Coffee");
    menu->items[menu->count].price = 2.5;
    menu->items[menu->count].quantity = 0;
    menu->count++;
    
    strcpy(menu->items[menu->count].name, "Tea");
    menu->items[menu->count].price = 2.0;
    menu->items[menu->count].quantity = 0;
    menu->count++;
    
    strcpy(menu->items[menu->count].name, "Sandwich");
    menu->items[menu->count].price = 5.0;
    menu->items[menu->count].quantity = 0;
    menu->count++;
    
    strcpy(menu->items[menu->count].name, "Cake");
    menu->items[menu->count].price = 3.0;
    menu->items[menu->count].quantity = 0;
    menu->count++;
    
    strcpy(menu->items[menu->count].name, "Juice");
    menu->items[menu->count].price = 1.5;
    menu->items[menu->count].quantity = 0;
    menu->count++;
}

void displayMenu(Menu *menu) {
    printf("\nAvailable Items:\n");
    for (int i = 0; i < menu->count; ++i) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

void takeOrder(Menu *menu) {
    int choice, quantity;
    char another;
    do {
        displayMenu(menu);
        printf("Select item (1-%d): ", menu->count);
        scanf("%d", &choice);
        if (choice < 1 || choice > menu->count) {
            printf("Invalid choice. Try again.\n");
            continue;
        }
        printf("Enter quantity: ");
        scanf("%d", &quantity);
        menu->items[choice - 1].quantity += quantity;
        printf("Added %d %s(s) to your order.\n", quantity, menu->items[choice - 1].name);
        printf("Would you like to add another item? (y/n): ");
        scanf(" %c", &another);
    } while (another == 'y' || another == 'Y');
}

void generateBill(Menu *menu) {
    float total = 0.0;
    printf("\nYour Bill:\n");
    printf("====================================\n");
    for (int i = 0; i < menu->count; ++i) {
        if (menu->items[i].quantity > 0) {
            float itemTotal = menu->items[i].price * menu->items[i].quantity;
            printf("%s x %d - $%.2f\n", menu->items[i].name, menu->items[i].quantity, itemTotal);
            total += itemTotal;
        }
    }
    printf("------------------------------------\n");
    printf("Total Amount: $%.2f\n", total);
    printf("====================================\n");
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);
    
    printf("Welcome to the C Cafe Billing System\n");
    takeOrder(&cafeMenu);
    
    generateBill(&cafeMenu);
    
    printf("Thank you for visiting C Cafe!\n");
    return 0;
}