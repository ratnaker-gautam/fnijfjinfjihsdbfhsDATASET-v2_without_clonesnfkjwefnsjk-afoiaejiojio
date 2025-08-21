//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 1000

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int num_items;
} Warehouse;

void init_warehouse(Warehouse* w) {
    w->num_items = 0;
}

void add_item_to_warehouse(Warehouse* w, const char* name, int quantity) {
    if (w->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Item item;
    strcpy(item.name, name);
    item.quantity = quantity;

    w->items[w->num_items] = item;
    w->num_items++;
}

void print_warehouse_contents(const Warehouse* w) {
    printf("Warehouse Contents:\n");
    for (int i = 0; i < w->num_items; i++) {
        printf("%s: %d\n", w->items[i].name, w->items[i].quantity);
    }
}

void main() {
    Warehouse w;
    init_warehouse(&w);

    add_item_to_warehouse(&w, "Neon Lights", 50);
    add_item_to_warehouse(&w, "Cyberdeck", 10);
    add_item_to_warehouse(&w, "Katana", 5);

    print_warehouse_contents(&w);
}