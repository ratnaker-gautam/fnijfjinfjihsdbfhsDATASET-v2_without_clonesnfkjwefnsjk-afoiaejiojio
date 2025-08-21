//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 20
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char price[MAX_PRICE_LEN];
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Menu;

void add_item(Menu* menu, char* name, char* price) {
    if (menu->num_items >= MAX_ITEMS) {
        printf("Error: Menu is full.\n");
        return;
    }

    strcpy(menu->items[menu->num_items].name, name);
    strcpy(menu->items[menu->num_items].price, price);

    menu->num_items++;
}

void display_menu(Menu* menu) {
    printf("--- Menu ---\n");
    for (int i = 0; i < menu->num_items; i++) {
        printf("%s: %s\n", menu->items[i].name, menu->items[i].price);
    }
}

void order(Menu* menu, char* order) {
    int index = -1;
    for (int i = 0; i < menu->num_items; i++) {
        if (strcmp(menu->items[i].name, order) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: Item not found.\n");
        return;
    }

    printf("Order: %s\n", order);
    printf("Price: %s\n", menu->items[index].price);
}

int main() {
    Menu menu;
    menu.num_items = 0;

    add_item(&menu, "Coffee", "3.50");
    add_item(&menu, "Tea", "2.00");
    add_item(&menu, "Cake", "4.50");

    display_menu(&menu);

    order(&menu, "Coffee");
    order(&menu, "Cake");

    return 0;
}