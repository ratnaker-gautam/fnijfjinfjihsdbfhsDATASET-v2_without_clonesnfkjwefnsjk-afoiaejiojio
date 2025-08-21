//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int stock;
} Product;

typedef struct {
    char name[50];
    Product items[10];
    int count;
} Shelf;

typedef struct {
    Shelf shelves[5];
    int num_shelves;
} Warehouse;

void initWarehouse(Warehouse *warehouse, int num_shelves) {
    warehouse->num_shelves = num_shelves;
    for (int i = 0; i < num_shelves; i++) {
        strcpy(warehouse->shelves[i].name, "");
        warehouse->shelves[i].count = 0;
    }
}

void addProduct(Shelf *shelf, const char *product_name, int stock) {
    for (int i = 0; i < shelf->count; i++) {
        if (strcmp(product_name, shelf->items[i].name) == 0) {
            shelf->items[i].stock += stock;
            return;
        }
    }

    strcpy(shelf->items[shelf->count].name, product_name);
    shelf->items[shelf->count].stock = stock;
    shelf->count++;
}

void displayShelf(const Shelf *shelf) {
    printf("\nShelf %s:\n", shelf->name);
    for (int i = 0; i < shelf->count; i++) {
        printf("%s: %d\n", shelf->items[i].name, shelf->items[i].stock);
    }
}

void displayWarehouse(const Warehouse *warehouse) {
    printf("\nWarehouse:\n");
    for (int i = 0; i < warehouse->num_shelves; i++) {
        printf("Shelf %s:\n", warehouse->shelves[i].name);
        if (strlen(warehouse->shelves[i].name) > 0) {
            displayShelf(&warehouse->shelves[i]);
        }
    }
}

int main() {
    Warehouse my_warehouse;
    initWarehouse(&my_warehouse, 5);

    strcpy(my_warehouse.shelves[0].name, "Love");
    addProduct(&my_warehouse.shelves[0], "Roses", 10);
    addProduct(&my_warehouse.shelves[0], "Chocolates", 5);

    strcpy(my_warehouse.shelves[1].name, "Passion");
    addProduct(&my_warehouse.shelves[1], "Wine", 3);
    addProduct(&my_warehouse.shelves[1], "Candles", 7);

    displayWarehouse(&my_warehouse);

    return 0;
}