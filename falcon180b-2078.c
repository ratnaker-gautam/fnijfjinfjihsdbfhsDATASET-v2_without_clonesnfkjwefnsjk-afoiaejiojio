//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char price[MAX_PRICE_LENGTH];
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Menu;

void add_item(Menu *menu, char *name, char *price) {
    if (menu->num_items >= MAX_ITEMS) {
        printf("Error: too many items\n");
        return;
    }
    strcpy(menu->items[menu->num_items].name, name);
    strcpy(menu->items[menu->num_items].price, price);
    menu->num_items++;
}

void print_menu(Menu *menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->num_items; i++) {
        printf("%s - $%.2f\n", menu->items[i].name, atof(menu->items[i].price));
    }
}

void add_order(Menu *menu, char *order) {
    for (int i = 0; i < menu->num_items; i++) {
        if (strcmp(menu->items[i].name, order) == 0) {
            printf("Order added: %s\n", order);
            return;
        }
    }
    printf("Error: item not found\n");
}

void calculate_total(Menu *menu, int num_orders) {
    float total = 0.0;
    for (int i = 0; i < num_orders; i++) {
        for (int j = 0; j < menu->num_items; j++) {
            if (strcmp(menu->items[j].name, menu->items[i].name) == 0) {
                total += atof(menu->items[j].price);
                break;
            }
        }
    }
    printf("Total: $%.2f\n", total);
}

int main() {
    Menu menu;
    menu.num_items = 0;
    add_item(&menu, "Coffee", "3.50");
    add_item(&menu, "Tea", "2.00");
    add_item(&menu, "Cake", "4.00");
    add_item(&menu, "Sandwich", "5.50");
    print_menu(&menu);
    add_order(&menu, "Coffee");
    add_order(&menu, "Cake");
    calculate_total(&menu, 2);
    return 0;
}