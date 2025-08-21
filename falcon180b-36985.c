//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[MAX_SIZE];
    int size;
    int capacity;
    int current_stock;
    Item *items;
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
    strcpy(warehouse->name, "Default Warehouse");
    warehouse->size = 0;
    warehouse->capacity = 0;
    warehouse->current_stock = 0;
    warehouse->items = NULL;
}

void add_item(Warehouse *warehouse, char *name, int quantity, float price) {
    if (warehouse->current_stock >= warehouse->capacity) {
        printf("Warehouse is full. Cannot add more items.\n");
        return;
    }

    Item *item = (Item *) malloc(sizeof(Item));
    if (item == NULL) {
        printf("Memory error. Cannot allocate space for new item.\n");
        return;
    }

    strcpy(item->name, name);
    item->quantity = quantity;
    item->price = price;

    warehouse->items = (Item *) realloc(warehouse->items, sizeof(Item) * ++warehouse->current_stock);
    if (warehouse->items == NULL) {
        printf("Memory error. Cannot reallocate space for items.\n");
        free(item);
        return;
    }

    warehouse->items[warehouse->current_stock - 1] = *item;
    free(item);
}

void remove_item(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->current_stock; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            free(warehouse->items[i].name);
            warehouse->items[i] = warehouse->items[--warehouse->current_stock];
            break;
        }
    }
}

void display_items(Warehouse *warehouse) {
    int i;
    for (i = 0; i < warehouse->current_stock; i++) {
        printf("%s - %d units - $%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_item(&warehouse, "Apples", 100, 0.50);
    add_item(&warehouse, "Oranges", 200, 0.75);
    add_item(&warehouse, "Bananas", 300, 0.25);

    display_items(&warehouse);

    remove_item(&warehouse, "Apples");

    display_items(&warehouse);

    return 0;
}