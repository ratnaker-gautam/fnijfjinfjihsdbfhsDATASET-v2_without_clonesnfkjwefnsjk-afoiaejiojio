//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: introspective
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
    int total_items;
} Menu;

Menu createMenu() {
    Menu menu;
    menu.total_items = 0;

    strcpy(menu.items[0].name, "Coffee");
    menu.items[0].price = 3.00;
    menu.items[0].quantity = 0;

    strcpy(menu.items[1].name, "Tea");
    menu.items[1].price = 2.50;
    menu.items[1].quantity = 0;
    
    strcpy(menu.items[2].name, "Sandwich");
    menu.items[2].price = 5.00;
    menu.items[2].quantity = 0;

    strcpy(menu.items[3].name, "Burger");
    menu.items[3].price = 6.00;
    menu.items[3].quantity = 0;

    strcpy(menu.items[4].name, "Juice");
    menu.items[4].price = 2.00;
    menu.items[4].quantity = 0;

    menu.total_items = 5;
    return menu;
}

void displayMenu(Menu menu) {
    printf("\n*** Cafe Menu ***\n");
    for (int i = 0; i < menu.total_items; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu.items[i].name, menu.items[i].price);
    }
    printf("0. Exit\n");
}

void takeOrder(Menu *menu) {
    int choice;
    printf("\nEnter the item number you want to order: ");
    while (1) {
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
        if (choice < 1 || choice > menu->total_items) {
            printf("Invalid choice, please try again: ");
            continue;
        }
        printf("Enter quantity of %s: ", menu->items[choice - 1].name);
        int quantity;
        scanf("%d", &quantity);
        
        menu->items[choice - 1].quantity += quantity;
        printf("Added %d x %s to your order.\n", quantity, menu->items[choice - 1].name);
    }
}

void calculateBill(Menu menu) {
    float total = 0;
    printf("\n*** Your Bill ***\n");
    for (int i = 0; i < menu.total_items; i++) {
        if (menu.items[i].quantity > 0) {
            float item_total = menu.items[i].price * menu.items[i].quantity;
            printf("%s (x%d) - $%.2f\n", menu.items[i].name, menu.items[i].quantity, item_total);
            total += item_total;
        }
    }
    printf("Total Amount: $%.2f\n", total);
}

void clearOrder(Menu *menu) {
    for (int i = 0; i < menu->total_items; i++) {
        menu->items[i].quantity = 0;
    }
    printf("\nOrder cleared!\n");
}

int main() {
    Menu cafeMenu = createMenu();
    int choice;

    while (1) {
        displayMenu(cafeMenu);
        printf("Please select an option: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Thank you for visiting. Goodbye!\n");
            break;
        } else if (choice == 1) {
            takeOrder(&cafeMenu);
        } else if (choice == 2) {
            calculateBill(cafeMenu);
        } else if (choice == 3) {
            clearOrder(&cafeMenu);
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
    
    return 0;
}