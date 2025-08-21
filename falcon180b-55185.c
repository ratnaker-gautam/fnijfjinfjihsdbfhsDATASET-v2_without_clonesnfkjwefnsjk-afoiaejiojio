//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Inventory;

void init_inventory(Inventory *inv) {
    inv->num_items = 0;
}

void add_item(Inventory *inv, char *name, int quantity, float price) {
    if (inv->num_items >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(inv->items[inv->num_items].name, name);
    inv->items[inv->num_items].quantity = quantity;
    inv->items[inv->num_items].price = price;

    inv->num_items++;
}

void remove_item(Inventory *inv, char *name) {
    int i;

    for (i = 0; i < inv->num_items; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            inv->num_items--;

            for (; i < inv->num_items; i++) {
                inv->items[i] = inv->items[i + 1];
            }

            return;
        }
    }

    printf("Error: Item not found.\n");
}

void display_inventory(Inventory *inv) {
    printf("Name\tQuantity\tPrice\n");

    for (int i = 0; i < inv->num_items; i++) {
        printf("%s\t%d\t%.2f\n", inv->items[i].name, inv->items[i].quantity, inv->items[i].price);
    }
}

int main() {
    Inventory inv;
    init_inventory(&inv);

    add_item(&inv, "Aspirin", 50, 5.99);
    add_item(&inv, "Bandages", 100, 2.49);
    add_item(&inv, "Antiseptic", 30, 9.99);

    display_inventory(&inv);

    remove_item(&inv, "Aspirin");

    display_inventory(&inv);

    return 0;
}