//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 20
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    double price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Menu;

void init_menu(Menu* menu) {
    menu->num_items = 0;
}

int add_item(Menu* menu, const char* name, const char* description, double price) {
    if (menu->num_items >= MAX_ITEMS) {
        return -1;
    }

    Item item = {
       .name = strndup(name, MAX_NAME_LENGTH),
       .description = strndup(description, MAX_DESCRIPTION_LENGTH),
       .price = price
    };

    menu->items[menu->num_items++] = item;
    return 0;
}

int main() {
    Menu menu;
    init_menu(&menu);

    add_item(&menu, "Coffee", "A hot beverage made from roasted coffee beans", 2.99);
    add_item(&menu, "Tea", "A hot beverage made from steeped tea leaves", 1.99);
    add_item(&menu, "Cake", "A sweet baked dessert", 4.99);

    int choice;
    double total = 0;

    while (1) {
        printf("Cafe Menu:\n");
        for (int i = 0; i < menu.num_items; i++) {
            printf("%d. %s: $%.2f\n", i+1, menu.items[i].name, menu.items[i].price);
        }

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice > 0 && choice <= menu.num_items) {
            total += menu.items[choice-1].price;
            printf("You ordered %s for $%.2f.\n", menu.items[choice-1].name, menu.items[choice-1].price);
        } else {
            printf("Invalid choice.\n");
        }
    }

    printf("Total: $%.2f\n", total);

    return 0;
}