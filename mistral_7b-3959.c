//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int stock;
} Inventory;

typedef struct {
    int id;
    char description[100];
    Inventory stock;
} Item;

typedef struct {
    Item items[10];
    int count;
} Warehouse;

void add_item(Warehouse* warehouse, char* name, int stock) {
    for (int i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].stock.name, name) == 0) {
            warehouse->items[i].stock.stock += stock;
            return;
        }
    }

    strcpy(warehouse->items[warehouse->count].stock.name, name);
    warehouse->items[warehouse->count].stock.stock = stock;
    strcpy(warehouse->items[warehouse->count].description, "");
    warehouse->count++;
}

void remove_item(Warehouse* warehouse, char* name) {
    for (int i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].stock.name, name) == 0) {
            for (int j = i; j < warehouse->count - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->count--;
            return;
        }
    }
}

void print_inventory(Warehouse* warehouse) {
    for (int i = 0; i < warehouse->count; i++) {
        printf("%s: %d %s\n", warehouse->items[i].stock.name, warehouse->items[i].stock.stock, warehouse->items[i].description);
    }
}

int main() {
    Warehouse warehouse = { {0} };

    add_item(&warehouse, "Apple", 100);
    add_item(&warehouse, "Banana", 50);
    add_item(&warehouse, "Apple", 75);
    add_item(&warehouse, "Orange", 25);

    print_inventory(&warehouse);

    remove_item(&warehouse, "Banana");

    print_inventory(&warehouse);

    return 0;
}