//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_PRICE_LEN 10
#define MAX_TAX_RATE 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    char price[MAX_PRICE_LEN];
    int tax;
} item;

typedef struct {
    int num_items;
    item items[MAX_ITEMS];
} menu;

menu create_menu(int num_items) {
    menu new_menu;
    new_menu.num_items = num_items;

    for (int i = 0; i < num_items; i++) {
        new_menu.items[i].tax = 0;
        strcpy(new_menu.items[i].name, "");
        strcpy(new_menu.items[i].description, "");
        strcpy(new_menu.items[i].price, "");
    }

    return new_menu;
}

void add_item(menu *menu, int index, char *name, char *description, char *price, int tax) {
    strcpy(menu->items[index].name, name);
    strcpy(menu->items[index].description, description);
    strcpy(menu->items[index].price, price);
    menu->items[index].tax = tax;
}

void display_menu(menu menu) {
    printf("Cafe Menu\n");

    for (int i = 0; i < menu.num_items; i++) {
        printf("%d. %s - $%.2f - %d%% Tax\n", i + 1, menu.items[i].name, atof(menu.items[i].price), menu.items[i].tax);
    }
}

int main() {
    menu menu = create_menu(5);

    add_item(&menu, 0, "Coffee", "Hot and fresh", "3.50", 5);
    add_item(&menu, 1, "Tea", "A variety of teas", "2.50", 0);
    add_item(&menu, 2, "Sandwich", "Freshly made", "6.00", 10);
    add_item(&menu, 3, "Pastry", "Delicious and sweet", "3.75", 8);
    add_item(&menu, 4, "Soup", "Homemade and hearty", "4.50", 0);

    display_menu(menu);

    return 0;
}