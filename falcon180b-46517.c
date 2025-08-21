//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MENU_ITEMS 50
#define MAX_MENU_ITEM_NAME_LEN 30
#define MAX_MENU_ITEM_PRICE 1000

typedef struct {
    char name[MAX_MENU_ITEM_NAME_LEN];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_MENU_ITEMS];
    int numItems;
} Menu;

void initMenu(Menu *menu) {
    menu->numItems = 0;
}

void addMenuItem(Menu *menu, char *name, float price) {
    if (menu->numItems >= MAX_MENU_ITEMS) {
        printf("Error: Maximum number of menu items reached.\n");
        return;
    }

    strcpy(menu->items[menu->numItems].name, name);
    menu->items[menu->numItems].price = price;

    menu->numItems++;
}

void printMenu(Menu *menu) {
    printf("Menu:\n");

    for (int i = 0; i < menu->numItems; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu->items[i].name, menu->items[i].price);
    }
}

int main() {
    Menu menu;
    initMenu(&menu);

    addMenuItem(&menu, "Coffee", 3.50);
    addMenuItem(&menu, "Tea", 2.50);
    addMenuItem(&menu, "Cake", 5.00);

    int choice;
    printf("Welcome to the Cafe!\n");
    printf("Please choose an item from the menu:\n");
    printMenu(&menu);

    scanf("%d", &choice);

    if (choice < 1 || choice > menu.numItems) {
        printf("Invalid choice.\n");
    } else {
        printf("You chose: %s - $%.2f\n", menu.items[choice - 1].name, menu.items[choice - 1].price);
    }

    return 0;
}