//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU_ITEMS 100
#define MAX_MENU_ITEM_NAME_LENGTH 50
#define MAX_MENU_ITEM_PRICE 1000

typedef struct {
    char name[MAX_MENU_ITEM_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_MENU_ITEMS];
    int numItems;
} Menu;

void initMenu(Menu* menu) {
    menu->numItems = 0;
}

void addMenuItem(Menu* menu, char* name, float price) {
    if (menu->numItems >= MAX_MENU_ITEMS) {
        printf("Error: menu is full\n");
        return;
    }

    strcpy(menu->items[menu->numItems].name, name);
    menu->items[menu->numItems].price = price;
    menu->numItems++;
}

void printMenu(Menu* menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->numItems; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu->items[i].name, menu->items[i].price);
    }
}

void placeOrder(Menu* menu, int numItems, int* order) {
    printf("Enter the numbers of the items you want to order (separated by spaces): ");
    scanf("%d", &order[0]);
    for (int i = 1; i < numItems; i++) {
        scanf(" %d", &order[i]);
    }
}

void calculateTotal(Menu* menu, int numItems, int* order, float* total) {
    *total = 0.0;
    for (int i = 0; i < numItems; i++) {
        *total += menu->items[order[i]-1].price;
    }
}

int main() {
    Menu menu;
    initMenu(&menu);

    addMenuItem(&menu, "Hamburger", 5.99);
    addMenuItem(&menu, "Fries", 2.99);
    addMenuItem(&menu, "Coke", 1.99);

    int numItems = menu.numItems;
    int order[numItems];
    float total;

    placeOrder(&menu, numItems, order);
    calculateTotal(&menu, numItems, order, &total);

    printf("Your order:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - $%.2f\n", order[i]+1, menu.items[order[i]].name, menu.items[order[i]].price);
    }

    printf("Total: $%.2f\n", total);

    return 0;
}