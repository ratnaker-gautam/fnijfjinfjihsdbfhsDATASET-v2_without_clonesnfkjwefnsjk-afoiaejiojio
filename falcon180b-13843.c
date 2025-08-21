//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: authentic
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

int add_item(Warehouse* w, char* name, int quantity) {
    if (w->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return -1;
    }

    Item* i = &w->items[w->num_items];
    strcpy(i->name, name);
    i->quantity = quantity;
    w->num_items++;

    printf("Item '%s' added to warehouse.\n", name);
    return 0;
}

void print_warehouse(Warehouse* w) {
    printf("Warehouse inventory:\n");
    for (int i = 0; i < w->num_items; i++) {
        printf("Item %d: %s (%d units)\n", i+1, w->items[i].name, w->items[i].quantity);
    }
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, "Apples", 100);
    add_item(&w, "Oranges", 200);
    add_item(&w, "Bananas", 300);

    print_warehouse(&w);

    return 0;
}