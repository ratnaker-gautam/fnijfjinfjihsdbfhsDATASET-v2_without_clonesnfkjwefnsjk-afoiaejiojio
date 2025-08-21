//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_ITEMS];
    int count;
} Menu;

void initializeMenu(Menu *menu) {
    menu->count = 0;

    // Adding some sample items to the menu
    strcpy(menu->items[menu->count++].name, "Espresso");
    menu->items[menu->count - 1].price = 2.50;

    strcpy(menu->items[menu->count++].name, "Cappuccino");
    menu->items[menu->count - 1].price = 3.00;

    strcpy(menu->items[menu->count++].name, "Latte");
    menu->items[menu->count - 1].price = 3.50;

    strcpy(menu->items[menu->count++].name, "Americano");
    menu->items[menu->count - 1].price = 2.00;

    strcpy(menu->items[menu->count++].name, "Mocha");
    menu->items[menu->count - 1].price = 3.75;
}

void printMenu(Menu *menu) {
    printf("\nWelcome to Our Cafe! Here's our Menu:\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < menu->count; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
    printf("--------------------------------------------------\n");
}

void generateBill(Menu *menu) {
    int choice;
    int quantity;
    float total = 0;

    printf("How many different items would you like to order? ");
    int item_count;
    scanf("%d", &item_count);

    for (int i = 0; i < item_count; i++) {
        printf("Enter the item number (1-%d): ", menu->count);
        scanf("%d", &choice);
        if (choice < 1 || choice > menu->count) {
            printf("Invalid choice, please try again.\n");
            i--;
            continue;
        }
        printf("Enter the quantity for %s: ", menu->items[choice - 1].name);
        scanf("%d", &quantity);
        
        total += menu->items[choice - 1].price * quantity;
        printf("Added %d x %s to your order. Total so far: $%.2f\n", 
               quantity, menu->items[choice - 1].name, total);
    }

    printf("\nThank you for your order! Your total bill is: $%.2f\n", total);
}

int main() {
    Menu cafeMenu;
    initializeMenu(&cafeMenu);
    
    printMenu(&cafeMenu);
    generateBill(&cafeMenu);
    
    printf("We appreciate your business! Have a great day!\n");
    return 0;
}