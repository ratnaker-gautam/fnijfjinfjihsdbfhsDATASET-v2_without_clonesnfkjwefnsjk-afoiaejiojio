//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU_ITEMS 100
#define MAX_MENU_ITEM_NAME_LEN 50
#define MAX_MENU_ITEM_PRICE 10000
#define MAX_MENU_ITEM_QUANTITY 100

typedef struct {
    char name[MAX_MENU_ITEM_NAME_LEN];
    int price;
    int quantity;
} MenuItem;

typedef struct {
    MenuItem items[MAX_MENU_ITEMS];
    int numItems;
} Menu;

void initMenu(Menu *menu) {
    menu->numItems = 0;
}

void addMenuItem(Menu *menu, const char *name, int price, int quantity) {
    if (menu->numItems >= MAX_MENU_ITEMS) {
        printf("Error: Menu is full.\n");
        return;
    }

    strncpy(menu->items[menu->numItems].name, name, MAX_MENU_ITEM_NAME_LEN);
    menu->items[menu->numItems].price = price;
    menu->items[menu->numItems].quantity = quantity;

    menu->numItems++;
}

void printMenu(const Menu *menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->numItems; i++) {
        printf("%d. %s - $%d (Quantity: %d)\n", i + 1, menu->items[i].name, menu->items[i].price, menu->items[i].quantity);
    }
}

int main() {
    Menu menu;
    initMenu(&menu);

    addMenuItem(&menu, "Coffee", 5, 10);
    addMenuItem(&menu, "Tea", 3, 20);
    addMenuItem(&menu, "Cake", 8, 5);

    int choice;
    while (1) {
        printMenu(&menu);

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice > 0 && choice <= menu.numItems) {
            MenuItem *item = &menu.items[choice - 1];
            printf("You ordered %s for $%d.\n", item->name, item->price);

            if (item->quantity > 0) {
                item->quantity--;
            } else {
                printf("Sorry, %s is out of stock.\n", item->name);
            }
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}