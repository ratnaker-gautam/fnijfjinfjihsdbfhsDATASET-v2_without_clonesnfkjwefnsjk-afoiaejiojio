//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

void initializeMenu(Menu *menu) {
    menu->count = 0;

    strcpy(menu->items[menu->count].name, "Coffee");
    menu->items[menu->count++].price = 2.50;

    strcpy(menu->items[menu->count].name, "Tea");
    menu->items[menu->count++].price = 2.00;

    strcpy(menu->items[menu->count].name, "Sandwich");
    menu->items[menu->count++].price = 5.00;

    strcpy(menu->items[menu->count].name, "Cake");
    menu->items[menu->count++].price = 3.50;

    strcpy(menu->items[menu->count].name, "Juice");
    menu->items[menu->count++].price = 2.75;

    printf("Welcome to our lovely Cafe! Our menu is set up and ready to go!\n");
}

void displayMenu(Menu *menu) {
    printf("\n----- Cafe Menu -----\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("----------------------\n");
}

void takeOrder(Menu *menu, float *totalPrice) {
    int choice, quantity;

    while (1) {
        printf("\nEnter the item number to order (0 to finish): ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Thank you for your orders! Let's calculate your total!\n");
            break;
        } else if (choice < 1 || choice > menu->count) {
            printf("Invalid choice. Please try again!\n");
            continue;
        }

        printf("How many would you like to order? ");
        scanf("%d", &quantity);
        
        if (quantity < 1) {
            printf("You need to order at least 1!\n");
            continue;
        }

        *totalPrice += menu->items[choice - 1].price * quantity;
        printf("Added %d x %s to your order. Current total: $%.2f\n", quantity, menu->items[choice - 1].name, *totalPrice);
    }
}

void printReceipt(float totalPrice) {
    printf("\n----- Your Receipt -----\n");
    printf("Total Amount: $%.2f\n", totalPrice);
    printf("Thank you for visiting our Cafe! We hope to see you again soon!\n");
    printf("------------------------\n");
}

int main() {
    Menu cafeMenu;
    float total = 0.0;

    initializeMenu(&cafeMenu);
    displayMenu(&cafeMenu);
    takeOrder(&cafeMenu, &total);
    printReceipt(total);

    return 0;
}