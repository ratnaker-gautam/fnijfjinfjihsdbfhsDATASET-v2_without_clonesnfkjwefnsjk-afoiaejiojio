//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Inventory;

void add_item(Inventory* inv, char* name, int quantity, float price) {
    if (inv->num_items >= MAX_ITEMS) {
        printf("Inventory is full. Cannot add item.\n");
        return;
    }

    strcpy(inv->items[inv->num_items].name, name);
    inv->items[inv->num_items].quantity = quantity;
    inv->items[inv->num_items].price = price;

    inv->num_items++;
}

void remove_item(Inventory* inv, char* name) {
    int i;
    for (i = 0; i < inv->num_items; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            inv->num_items--;
            memmove(&inv->items[i], &inv->items[i + 1], (inv->num_items - i) * sizeof(Item));
            break;
        }
    }
}

void update_item(Inventory* inv, char* name, int quantity, float price) {
    int i;
    for (i = 0; i < inv->num_items; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            inv->items[i].quantity = quantity;
            inv->items[i].price = price;
            break;
        }
    }
}

void print_inventory(Inventory* inv) {
    int i;
    for (i = 0; i < inv->num_items; i++) {
        printf("%s - %d units - $%.2f\n", inv->items[i].name, inv->items[i].quantity, inv->items[i].price);
    }
}

int main() {
    Inventory inv;
    inv.num_items = 0;

    add_item(&inv, "Aspirin", 100, 0.50);
    add_item(&inv, "Bandages", 50, 1.00);
    add_item(&inv, "Cough Syrup", 20, 2.50);

    print_inventory(&inv);

    remove_item(&inv, "Aspirin");

    print_inventory(&inv);

    update_item(&inv, "Bandages", 75, 1.25);

    print_inventory(&inv);

    return 0;
}