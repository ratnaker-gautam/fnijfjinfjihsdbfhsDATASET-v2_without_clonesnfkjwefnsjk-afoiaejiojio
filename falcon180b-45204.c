//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} menu_item;

int num_items;
menu_item menu[MAX_ITEMS];

void add_item(char* name, float price) {
    if (num_items < MAX_ITEMS) {
        strcpy(menu[num_items].name, name);
        menu[num_items].price = price;
        num_items++;
    } else {
        printf("Error: menu is full.\n");
    }
}

void print_menu() {
    printf("Menu:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu[i].name, menu[i].price);
    }
}

int main() {
    num_items = 0;
    add_item("Coffee", 3.50);
    add_item("Tea", 2.50);
    add_item("Latte", 4.50);
    add_item("Cappuccino", 5.00);
    add_item("Espresso", 2.75);
    add_item("Hot Chocolate", 3.75);
    add_item("Iced Coffee", 4.25);
    add_item("Iced Tea", 3.00);
    add_item("Smoothie", 5.50);
    add_item("Bagel", 2.25);
    add_item("Croissant", 3.00);
    add_item("Muffin", 2.75);
    add_item("Cookie", 1.50);
    add_item("Cake Slice", 4.50);
    add_item("Sandwich", 6.25);
    add_item("Salad", 7.50);
    print_menu();
    return 0;
}