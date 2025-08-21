//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

typedef struct {
    int num_items;
    Item items[MAX_SIZE];
} Inventory;

void add_item(Inventory* inv, char* name, int quantity, float price) {
    int i;
    for (i = 0; i < inv->num_items; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            inv->items[i].quantity += quantity;
            return;
        }
    }
    if (inv->num_items >= MAX_SIZE) {
        printf("Error: Inventory is full.\n");
        return;
    }
    strcpy(inv->items[inv->num_items].name, name);
    inv->items[inv->num_items].quantity = quantity;
    inv->items[inv->num_items].price = price;
    inv->num_items++;
}

void remove_item(Inventory* inv, char* name, int quantity) {
    int i;
    for (i = 0; i < inv->num_items; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            if (inv->items[i].quantity >= quantity) {
                inv->items[i].quantity -= quantity;
            } else {
                printf("Error: Not enough %s in stock.\n", name);
            }
            return;
        }
    }
    printf("Error: %s not found in inventory.\n", name);
}

void display_inventory(Inventory* inv) {
    int i;
    for (i = 0; i < inv->num_items; i++) {
        printf("%-20s %10d $%.2f\n", inv->items[i].name, inv->items[i].quantity, inv->items[i].price);
    }
}

int main() {
    Inventory inv;
    inv.num_items = 0;

    add_item(&inv, "Swords", 50, 20.00);
    add_item(&inv, "Shields", 30, 15.00);
    add_item(&inv, "Armor", 20, 30.00);

    display_inventory(&inv);

    remove_item(&inv, "Swords", 10);

    display_inventory(&inv);

    return 0;
}