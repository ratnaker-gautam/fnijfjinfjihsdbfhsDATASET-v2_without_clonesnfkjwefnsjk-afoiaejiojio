//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MENU_ITEMS 50
#define MAX_ITEM_NAME_LEN 50
#define MAX_ITEM_PRICE 1000

typedef struct {
    char name[MAX_ITEM_NAME_LEN];
    float price;
} menu_item_t;

typedef struct {
    menu_item_t items[MAX_MENU_ITEMS];
    int num_items;
} menu_t;

void add_menu_item(menu_t *menu, char *name, float price) {
    if (menu->num_items >= MAX_MENU_ITEMS) {
        printf("Error: Menu is full.\n");
        return;
    }

    strcpy(menu->items[menu->num_items].name, name);
    menu->items[menu->num_items].price = price;
    menu->num_items++;
}

void display_menu(menu_t *menu) {
    printf("=== Menu ===\n");
    for (int i = 0; i < menu->num_items; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu->items[i].name, menu->items[i].price);
    }
}

void place_order(menu_t *menu, int customer_id) {
    printf("Customer %d is placing an order...\n", customer_id);
    display_menu(menu);

    char choice[MAX_ITEM_NAME_LEN];
    while (1) {
        printf("Enter your choice (1-%d): ", menu->num_items);
        scanf("%s", choice);

        int choice_num = atoi(choice) - 1;
        if (choice_num >= 0 && choice_num < menu->num_items) {
            printf("Customer %d ordered %s for $%.2f.\n", customer_id, menu->items[choice_num].name, menu->items[choice_num].price);
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }
}

int main() {
    menu_t menu;
    menu.num_items = 0;

    add_menu_item(&menu, "Coffee", 3.50);
    add_menu_item(&menu, "Tea", 2.50);
    add_menu_item(&menu, "Cake", 5.00);

    int num_customers = 5;
    for (int i = 1; i <= num_customers; i++) {
        place_order(&menu, i);
    }

    return 0;
}