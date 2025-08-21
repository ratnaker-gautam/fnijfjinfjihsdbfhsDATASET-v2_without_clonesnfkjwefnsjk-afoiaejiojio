//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct {
    char name[50];
    float price;
} Item;

typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Menu;

void init_menu(Menu *menu) {
    menu->num_items = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(menu->items[i].name, "");
        menu->items[i].price = 0;
    }
}

void add_item(Menu *menu, char *name, float price) {
    if (menu->num_items >= MAX_ITEMS) {
        printf("Menu is full.\n");
        return;
    }
    strcpy(menu->items[menu->num_items].name, name);
    menu->items[menu->num_items].price = price;
    menu->num_items++;
}

void print_menu(Menu *menu) {
    printf("Menu:\n");
    for (int i = 0; i < menu->num_items; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu->items[i].name, menu->items[i].price);
    }
}

void order(Menu *menu, int num_customers, float *total_cost) {
    for (int i = 0; i < num_customers; i++) {
        int choice;
        printf("Customer %d's order:\n", i+1);
        print_menu(menu);
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice >= 1 && choice <= menu->num_items) {
            *total_cost += menu->items[choice-1].price;
            printf("Thank you for your order of %s. Your total cost is $%.2f.\n", menu->items[choice-1].name, *total_cost);
        } else {
            printf("Invalid choice.\n");
        }
    }
}

int main() {
    Menu menu;
    init_menu(&menu);

    add_item(&menu, "Coffee", 2.50);
    add_item(&menu, "Tea", 1.75);
    add_item(&menu, "Cake", 3.99);

    float total_cost = 0;
    int num_customers = 2;

    order(&menu, num_customers, &total_cost);

    return 0;
}