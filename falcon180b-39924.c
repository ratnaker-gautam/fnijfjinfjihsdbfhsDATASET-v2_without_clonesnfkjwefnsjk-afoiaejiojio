//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MENU_ITEMS 50
#define MAX_MENU_ITEM_NAME_LENGTH 50
#define MAX_MENU_ITEM_PRICE 1000.00

typedef struct {
    char name[MAX_MENU_ITEM_NAME_LENGTH];
    double price;
} MenuItem;

typedef struct {
    MenuItem menuItems[MAX_MENU_ITEMS];
    int numMenuItems;
} Menu;

void initializeMenu(Menu* menu) {
    menu->numMenuItems = 0;
}

void addMenuItem(Menu* menu, const char* name, double price) {
    if (menu->numMenuItems >= MAX_MENU_ITEMS) {
        printf("Error: Menu is full.\n");
        return;
    }

    strcpy(menu->menuItems[menu->numMenuItems].name, name);
    menu->menuItems[menu->numMenuItems].price = price;

    menu->numMenuItems++;
}

void displayMenu(Menu menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu.numMenuItems; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu.menuItems[i].name, menu.menuItems[i].price);
    }
}

void placeOrder(Menu menu, int customerOrder[]) {
    double totalPrice = 0.0;

    for (int i = 0; i < menu.numMenuItems; i++) {
        if (customerOrder[i] > 0) {
            totalPrice += menu.menuItems[i].price * customerOrder[i];
        }
    }

    printf("Total price: $%.2f\n", totalPrice);
}

int main() {
    Menu menu;
    initializeMenu(&menu);

    addMenuItem(&menu, "Hamburger", 5.99);
    addMenuItem(&menu, "Fries", 2.99);
    addMenuItem(&menu, "Coke", 1.99);

    int customerOrder[MAX_MENU_ITEMS];

    printf("Welcome to our cafe!\n");
    displayMenu(menu);

    printf("Please enter your order (1-%d): ", menu.numMenuItems);
    for (int i = 0; i < menu.numMenuItems; i++) {
        scanf("%d", &customerOrder[i]);
    }

    placeOrder(menu, customerOrder);

    return 0;
}