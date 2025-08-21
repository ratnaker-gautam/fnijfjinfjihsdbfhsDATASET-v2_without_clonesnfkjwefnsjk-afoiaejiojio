//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU_ITEMS 20
#define MAX_MENU_ITEM_NAME_LENGTH 50
#define MAX_MENU_ITEM_DESCRIPTION_LENGTH 100
#define MAX_MENU_ITEM_PRICE 1000

typedef struct {
    char name[MAX_MENU_ITEM_NAME_LENGTH];
    char description[MAX_MENU_ITEM_DESCRIPTION_LENGTH];
    int price;
} MenuItem;

typedef struct {
    MenuItem menuItems[MAX_MENU_ITEMS];
    int numMenuItems;
} Menu;

void initMenu(Menu* menu) {
    menu->numMenuItems = 0;
}

void addMenuItem(Menu* menu, char* name, char* description, int price) {
    if (menu->numMenuItems >= MAX_MENU_ITEMS) {
        printf("Error: Menu is full\n");
        return;
    }

    strncpy(menu->menuItems[menu->numMenuItems].name, name, MAX_MENU_ITEM_NAME_LENGTH);
    strncpy(menu->menuItems[menu->numMenuItems].description, description, MAX_MENU_ITEM_DESCRIPTION_LENGTH);
    menu->menuItems[menu->numMenuItems].price = price;

    menu->numMenuItems++;
}

void printMenu(Menu* menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->numMenuItems; i++) {
        printf("%d. %s - %s - %d\n", i+1, menu->menuItems[i].name, menu->menuItems[i].description, menu->menuItems[i].price);
    }
}

void placeOrder(Menu* menu, int customerOrder[MAX_MENU_ITEMS]) {
    printf("Placing order...\n");
    for (int i = 0; i < menu->numMenuItems; i++) {
        if (strcmp(menu->menuItems[i].name, customerOrder[i]) == 0) {
            printf("%s ordered\n", menu->menuItems[i].name);
        } else {
            printf("Error: %s not found in menu\n", customerOrder[i]);
        }
    }
}

int main() {
    Menu menu;
    initMenu(&menu);

    addMenuItem(&menu, "Pizza", "Tomato sauce, cheese and pepperoni", 500);
    addMenuItem(&menu, "Pasta", "Spaghetti with meatballs and marinara sauce", 600);
    addMenuItem(&menu, "Burger", "Beef patty, lettuce, tomato, onion and mayo", 700);

    MenuItem* pizza = &menu.menuItems[0];
    printf("Ordering %s...\n", pizza->name);
    int customerOrder[MAX_MENU_ITEMS] = {0};
    strcpy(customerOrder[0], pizza->name);
    placeOrder(&menu, customerOrder);

    return 0;
}