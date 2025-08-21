//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char price[MAX_PRICE_LEN];
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Menu;

void init_menu(Menu *menu) {
    menu->num_items = 0;
}

void add_item(Menu *menu, char *name, char *price) {
    if (menu->num_items >= MAX_ITEMS) {
        printf("Error: Menu is full\n");
        return;
    }

    strcpy(menu->items[menu->num_items].name, name);
    strcpy(menu->items[menu->num_items].price, price);

    menu->num_items++;
}

void print_menu(Menu *menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->num_items; i++) {
        printf("%s - $%s\n", menu->items[i].name, menu->items[i].price);
    }
}

void place_order(Menu *menu, char *order) {
    Item *item = NULL;
    for (int i = 0; i < menu->num_items; i++) {
        if (strcmp(menu->items[i].name, order) == 0) {
            item = &menu->items[i];
            break;
        }
    }

    if (item == NULL) {
        printf("Error: Item not found\n");
        return;
    }

    printf("Order placed: %s - $%s\n", item->name, item->price);
}

int main() {
    Menu menu;
    init_menu(&menu);

    add_item(&menu, "Coffee", "2.50");
    add_item(&menu, "Tea", "1.75");
    add_item(&menu, "Cake", "3.25");

    print_menu(&menu);

    place_order(&menu, "Coffee");
    place_order(&menu, "Cake");

    return 0;
}