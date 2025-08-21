//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INVENTORY 100

struct store {
    char name[50];
    char location[50];
    int inventory[MAX_INVENTORY][3];
    int inventory_count;
};

struct store my_store = {
    "C Medical Store",
    "Main Street, Anytown",
    0
};

typedef struct {
    char name[50];
    float price;
    int quantity;
} item;

void add_item(struct store *store, const char *name, float price, int quantity) {
    if (store->inventory_count >= MAX_INVENTORY) {
        printf("Inventory is full.\n");
        return;
    }

    item new_item = {name, price, quantity};
    memcpy(&store->inventory[store->inventory_count], &new_item, sizeof(item));
    store->inventory_count++;
}

void remove_item(struct store *store, const char *name) {
    for (int i = 0; i < store->inventory_count; i++) {
        if (strcmp(store->inventory[i][0], name) == 0) {
            memmove(&store->inventory[i], &store->inventory[i + 1], (store->inventory_count - i - 1) * sizeof(item));
            store->inventory_count--;
            return;
        }
    }

    printf("Item not found in inventory.\n");
}

void display_inventory(struct store *store) {
    printf("Name\t\tPrice\tQuantity\n");
    for (int i = 0; i < store->inventory_count; i++) {
        printf("%s\t%.2f\t%d\n", store->inventory[i][0], store->inventory[i][1], store->inventory[i][2]);
    }
}

int main() {
    my_store.inventory[0][0] = "Bandages";
    my_store.inventory[0][1] = 2.50;
    my_store.inventory[0][2] = 50;

    my_store.inventory[1][0] = "Aspirin";
    my_store.inventory[1][1] = 1.25;
    my_store.inventory[1][2] = 100;

    my_store.inventory_count = 2;

    add_item(&my_store, "Gauze", 3.50, 25);

    printf("Initial Inventory:\n");
    display_inventory(&my_store);

    remove_item(&my_store, "Gauze");

    printf("Updated Inventory:\n");
    display_inventory(&my_store);

    return 0;
}