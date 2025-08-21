//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int num_items;
} Warehouse;

void init_warehouse(Warehouse* w) {
    w->num_items = 0;
}

void add_item(Warehouse* w, const char* name, int quantity, float price) {
    if (w->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }

    Item item;
    strncpy(item.name, name, MAX_ITEM_NAME_LENGTH);
    item.quantity = quantity;
    item.price = price;

    w->items[w->num_items++] = item;
}

void print_items(const Warehouse* w) {
    for (int i = 0; i < w->num_items; i++) {
        printf("%s - %d units - $%.2f\n", w->items[i].name, w->items[i].quantity, w->items[i].price);
    }
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, "Apples", 100, 0.50);
    add_item(&w, "Oranges", 200, 0.75);
    add_item(&w, "Bananas", 300, 0.25);

    print_items(&w);

    return 0;
}