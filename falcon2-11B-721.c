//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: genius
#include <stdio.h>
#include <stdlib.h>

typedef struct item {
    char name[50];
    float price;
    int quantity;
} Item;

typedef struct warehouse {
    Item items[10];
    int num_items;
    int max_capacity;
} Warehouse;

void initialize_warehouse(Warehouse* w) {
    w->num_items = 0;
    w->max_capacity = 10;
    for (int i = 0; i < w->max_capacity; i++) {
        Item item;
        strcpy(item.name, "Item ");
        item.price = 0.0;
        item.quantity = 0;
        w->items[i] = item;
    }
}

void add_item(Warehouse* w, char* name, float price, int quantity) {
    Item item;
    strcpy(item.name, name);
    item.price = price;
    item.quantity = quantity;
    if (w->num_items < w->max_capacity) {
        for (int i = w->num_items; i < w->max_capacity; i++) {
            w->items[i] = w->items[i + 1];
        }
        w->items[w->num_items] = item;
        w->num_items++;
    } else {
        printf("Warehouse is full. Cannot add item.\n");
    }
}

void remove_item(Warehouse* w, int index) {
    for (int i = index; i < w->num_items - 1; i++) {
        w->items[i] = w->items[i + 1];
    }
    w->num_items--;
}

void display_items(Warehouse* w) {
    printf("Items:\n");
    for (int i = 0; i < w->num_items; i++) {
        Item item = w->items[i];
        printf("Name: %s\n", item.name);
        printf("Price: %.2f\n", item.price);
        printf("Quantity: %d\n", item.quantity);
    }
}

int main() {
    Warehouse w;
    initialize_warehouse(&w);

    add_item(&w, "Widget", 19.99, 5);
    add_item(&w, "Gizmo", 14.99, 10);
    add_item(&w, "Doo-dad", 9.99, 3);

    display_items(&w);

    remove_item(&w, 0);
    remove_item(&w, 1);

    display_items(&w);

    return 0;
}