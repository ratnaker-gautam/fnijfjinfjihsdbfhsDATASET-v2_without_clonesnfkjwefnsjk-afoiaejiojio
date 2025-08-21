//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char price[MAX_PRICE_LEN];
} item;

int num_items;

item menu[MAX_ITEMS];

void add_item(char* name, char* price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: menu is full.\n");
        return;
    }

    menu[num_items].name[0] = '\0';
    strncat(menu[num_items].name, name, MAX_NAME_LEN - 1);

    menu[num_items].price[0] = '\0';
    strncat(menu[num_items].price, price, MAX_PRICE_LEN - 1);

    num_items++;
}

void print_menu() {
    printf("Menu:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - $%s\n", i+1, menu[i].name, menu[i].price);
    }
}

int main() {
    num_items = 0;

    add_item("Coffee", "2.50");
    add_item("Tea", "1.75");
    add_item("Cake", "3.99");

    print_menu();

    return 0;
}