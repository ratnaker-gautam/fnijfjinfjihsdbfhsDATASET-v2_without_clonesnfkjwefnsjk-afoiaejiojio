//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU_ITEMS 10
#define MAX_MENU_ITEM_NAME_LEN 50
#define MAX_MENU_ITEM_PRICE 10000

struct menu_item {
    char name[MAX_MENU_ITEM_NAME_LEN];
    int price;
};

void add_menu_item(struct menu_item *menu_items, int num_items, char *name, int price) {
    if (num_items >= MAX_MENU_ITEMS) {
        printf("Error: Maximum number of menu items reached.\n");
        return;
    }

    strncpy(menu_items[num_items].name, name, MAX_MENU_ITEM_NAME_LEN);
    menu_items[num_items].price = price;
    num_items++;
}

void display_menu(struct menu_item *menu_items, int num_items) {
    printf("Menu:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - $%d\n", i + 1, menu_items[i].name, menu_items[i].price);
    }
}

int main() {
    struct menu_item menu_items[MAX_MENU_ITEMS];
    int num_items = 0;

    add_menu_item(menu_items, num_items, "Coffee", 500);
    add_menu_item(menu_items, num_items, "Tea", 400);
    add_menu_item(menu_items, num_items, "Cake", 800);

    display_menu(menu_items, num_items);

    int choice;
    scanf("%d", &choice);

    if (choice < 1 || choice > num_items) {
        printf("Invalid choice.\n");
        return 1;
    }

    printf("You chose %s for $%d.\n", menu_items[choice - 1].name, menu_items[choice - 1].price);

    return 0;
}