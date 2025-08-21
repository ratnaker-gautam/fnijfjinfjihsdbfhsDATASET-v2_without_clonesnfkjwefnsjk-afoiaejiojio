//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    int num_items;
    Item items[100];
} Inventory;

void add_item(Inventory *inventory, Item item) {
    inventory->items[inventory->num_items++] = item;
}

void print_inventory(Inventory *inventory) {
    printf("Inventory:\n");
    for (int i = 0; i < inventory->num_items; i++) {
        printf("  %s x%d @ %g gp\n", inventory->items[i].name, inventory->items[i].quantity, inventory->items[i].price);
    }
}

int main() {
    Inventory inventory = {0};

    Item health_potion = {"Health Potion", 10, 10.0};
    add_item(&inventory, health_potion);

    Item mana_potion = {"Mana Potion", 5, 12.0};
    add_item(&inventory, mana_potion);

    Item sword = {"Sword", 1, 50.0};
    add_item(&inventory, sword);

    Item axe = {"Axe", 1, 40.0};
    add_item(&inventory, axe);

    Item bow = {"Bow", 1, 30.0};
    add_item(&inventory, bow);

    Item arrow = {"Arrow", 10, 1.0};
    add_item(&inventory, arrow);

    print_inventory(&inventory);

    return 0;
}