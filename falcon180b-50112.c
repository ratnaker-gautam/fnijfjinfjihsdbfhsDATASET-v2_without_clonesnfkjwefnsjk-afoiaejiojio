//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU_ITEMS 10

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    int numItems;
    MenuItem items[MAX_MENU_ITEMS];
} Menu;

void addMenuItem(Menu* menu, char* name, float price) {
    if (menu->numItems >= MAX_MENU_ITEMS) {
        printf("Error: Menu is full!\n");
        return;
    }

    strcpy(menu->items[menu->numItems].name, name);
    menu->items[menu->numItems].price = price;
    menu->numItems++;
}

void displayMenu(Menu* menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->numItems; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu->items[i].name, menu->items[i].price);
    }
}

void placeOrder(Menu* menu, char* order) {
    int index;

    printf("Enter the index of the item you want to order (1-%d): ", menu->numItems-1);
    scanf("%d", &index);

    if (index < 1 || index > menu->numItems-1) {
        printf("Invalid item index!\n");
        return;
    }

    printf("You ordered %s for $%.2f\n", menu->items[index-1].name, menu->items[index-1].price);
}

int main() {
    Menu menu;
    menu.numItems = 0;

    addMenuItem(&menu, "Hamburger", 4.99);
    addMenuItem(&menu, "Fries", 2.99);
    addMenuItem(&menu, "Drink", 1.99);

    displayMenu(&menu);

    char order[50];
    while (1) {
        placeOrder(&menu, order);
        printf("Do you want to order something else? (y/n): ");
        scanf(" %c", &order[0]);
        if (order[0] == 'n') break;
    }

    return 0;
}