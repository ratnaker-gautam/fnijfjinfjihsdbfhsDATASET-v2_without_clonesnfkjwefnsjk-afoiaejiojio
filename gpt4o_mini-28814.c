//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char name[50];
    float price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

void displayMenu(Menu *menu) {
    printf("---------- Cafe Menu ----------\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("-------------------------------\n");
}

void takeOrder(Menu *menu) {
    int choice, qty;
    float totalCost = 0.0;

    printf("Enter the item number you wish to order (0 to finish): ");
    while (1) {
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
        if (choice < 1 || choice > menu->count) {
            printf("Invalid item number. Please try again: ");
            continue;
        }
        printf("Enter quantity for %s: ", menu->items[choice - 1].name);
        scanf("%d", &qty);
        totalCost += (menu->items[choice - 1].price * qty);
        printf("%d x %s added to your bill.\n", qty, menu->items[choice - 1].name);
        printf("Enter the item number you wish to order (0 to finish): ");
    }
    printf("Your total bill is: $%.2f\n", totalCost);
}

void addItemToMenu(Menu *menu) {
    if (menu->count >= MAX_ITEMS) {
        printf("Menu is full. Cannot add more items.\n");
        return;
    }
    printf("Enter the name of the item: ");
    scanf(" %[^\n]s", menu->items[menu->count].name);
    printf("Enter the price of the item: ");
    scanf("%f", &menu->items[menu->count].price);
    menu->items[menu->count].quantity = 0; // Initialize quantity to 0
    menu->count++;
    printf("Item %s has been added to the menu.\n", menu->items[menu->count - 1].name);
}

void initializeMenu(Menu *menu) {
    strcpy(menu->items[0].name, "Coffee");
    menu->items[0].price = 2.5;
    strcpy(menu->items[1].name, "Tea");
    menu->items[1].price = 2.0;
    strcpy(menu->items[2].name, "Sandwich");
    menu->items[2].price = 5.0;
    strcpy(menu->items[3].name, "Cake");
    menu->items[3].price = 3.5;
    strcpy(menu->items[4].name, "Juice");
    menu->items[4].price = 3.0;
    menu->count = 5; // Initial number of items in the menu
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);
    int choice;

    while (1) {
        printf("--------- Cafe Billing System ---------\n");
        printf("1. Display Menu\n");
        printf("2. Take Order\n");
        printf("3. Add Item to Menu\n");
        printf("4. Exit\n");
        printf("---------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayMenu(&cafeMenu);
                break;
            case 2:
                takeOrder(&cafeMenu);
                break;
            case 3:
                addItemToMenu(&cafeMenu);
                break;
            case 4:
                printf("Thank you for using the Cafe Billing System!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    
    return 0;
}