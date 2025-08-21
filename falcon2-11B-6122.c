//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_ITEM_NAME 100

struct item {
    char name[MAX_ITEM_NAME];
    int quantity;
};

struct warehouse {
    struct item items[MAX_ITEMS];
    int num_items;
};

void add_item(struct warehouse *warehouse, const char *name, int quantity) {
    if (warehouse->num_items == MAX_ITEMS) {
        fprintf(stderr, "Error: Warehouse is full.\n");
        return;
    }

    strncpy(warehouse->items[warehouse->num_items].name, name, MAX_ITEM_NAME);
    warehouse->items[warehouse->num_items].quantity = quantity;
    warehouse->num_items++;
}

int remove_item(struct warehouse *warehouse, const char *name) {
    for (int i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            for (int j = i; j < warehouse->num_items - 1; j++) {
                strcpy(warehouse->items[j].name, warehouse->items[j + 1].name);
            }
            warehouse->num_items--;
            return 1;
        }
    }
    return 0;
}

void display_items(struct warehouse *warehouse) {
    printf("Items in Warehouse:\n");
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("Name: %s, Quantity: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    struct warehouse warehouse;
    memset(&warehouse, 0, sizeof(warehouse));

    add_item(&warehouse, "Item A", 100);
    add_item(&warehouse, "Item B", 200);
    add_item(&warehouse, "Item C", 150);

    display_items(&warehouse);

    remove_item(&warehouse, "Item A");

    display_items(&warehouse);

    return 0;
}