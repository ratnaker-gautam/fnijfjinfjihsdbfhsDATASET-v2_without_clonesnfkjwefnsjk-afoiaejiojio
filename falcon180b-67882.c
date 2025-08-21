//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU_ITEMS 10
#define MAX_MENU_ITEM_NAME_LENGTH 50
#define MAX_MENU_ITEM_PRICE 9999

typedef struct {
    char name[MAX_MENU_ITEM_NAME_LENGTH];
    int price;
} MenuItem;

typedef struct {
    MenuItem items[MAX_MENU_ITEMS];
    int numItems;
} Menu;

void addMenuItem(Menu* menu, char* name, int price) {
    if (menu->numItems >= MAX_MENU_ITEMS) {
        printf("Error: Menu is full.\n");
        return;
    }
    strcpy(menu->items[menu->numItems].name, name);
    menu->items[menu->numItems].price = price;
    menu->numItems++;
}

void printMenu(Menu* menu) {
    printf("MENU:\n");
    for (int i = 0; i < menu->numItems; i++) {
        printf("%d. %s - $%d\n", i+1, menu->items[i].name, menu->items[i].price);
    }
}

int main() {
    Menu menu;
    menu.numItems = 0;

    // Add menu items
    addMenuItem(&menu, "Burnt Toast", 3);
    addMenuItem(&menu, "Radioactive Coffee", 5);
    addMenuItem(&menu, "Mutant Omelette", 7);

    // Print menu
    printMenu(&menu);

    // Place order
    int order[MAX_MENU_ITEMS];
    int numOrders = 0;
    while (numOrders < MAX_MENU_ITEMS && scanf("%d", &order[numOrders]) == 1) {
        numOrders++;
    }

    // Calculate total cost
    int totalCost = 0;
    for (int i = 0; i < numOrders; i++) {
        for (int j = 0; j < menu.numItems; j++) {
            if (order[i] == j+1) {
                totalCost += menu.items[j].price;
                break;
            }
        }
    }

    // Print receipt
    printf("\nRECEIPT:\n");
    for (int i = 0; i < numOrders; i++) {
        for (int j = 0; j < menu.numItems; j++) {
            if (order[i] == j+1) {
                printf("%d. %s - $%d\n", order[i], menu.items[j].name, menu.items[j].price);
                break;
            }
        }
    }
    printf("Total Cost: $%d\n", totalCost);

    return 0;
}