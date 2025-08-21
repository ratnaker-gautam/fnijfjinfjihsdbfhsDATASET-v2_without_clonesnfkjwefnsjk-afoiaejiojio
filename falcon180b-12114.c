//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_ITEM_NAME_LENGTH 50

struct item {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
};

struct warehouse {
    struct item items[MAX_WAREHOUSE_SIZE];
    int num_items;
};

void init_warehouse(struct warehouse* w) {
    w->num_items = 0;
}

void add_item(struct warehouse* w, const char* name, int quantity) {
    if (w->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full, cannot add item.\n");
        return;
    }

    struct item* new_item = &w->items[w->num_items];
    strncpy(new_item->name, name, MAX_ITEM_NAME_LENGTH);
    new_item->quantity = quantity;

    w->num_items++;
}

void print_warehouse(const struct warehouse* w) {
    printf("Warehouse inventory:\n");
    for (int i = 0; i < w->num_items; i++) {
        printf("%s: %d\n", w->items[i].name, w->items[i].quantity);
    }
}

int main() {
    struct warehouse my_warehouse;
    init_warehouse(&my_warehouse);

    add_item(&my_warehouse, "Apples", 100);
    add_item(&my_warehouse, "Oranges", 50);
    add_item(&my_warehouse, "Bananas", 25);

    print_warehouse(&my_warehouse);

    return 0;
}