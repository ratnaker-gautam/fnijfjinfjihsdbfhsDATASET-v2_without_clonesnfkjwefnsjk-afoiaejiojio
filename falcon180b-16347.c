//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_WAREHOUSES 10

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char name[50];
    int capacity;
    int num_items;
    Item items[MAX_ITEMS];
} Warehouse;

void init_warehouse(Warehouse* w) {
    strcpy(w->name, "Default Warehouse");
    w->capacity = 1000;
    w->num_items = 0;
}

void add_item(Warehouse* w, Item* i) {
    if (w->num_items >= w->capacity) {
        printf("Warehouse is full. Cannot add item.\n");
        return;
    }

    w->items[w->num_items++] = *i;
}

void remove_item(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->num_items--;
            break;
        }
    }
}

void print_warehouse(Warehouse* w) {
    printf("Warehouse Name: %s\n", w->name);
    printf("Capacity: %d items\n", w->capacity);
    printf("Number of Items: %d\n", w->num_items);

    printf("\nItems:\n");
    int i;
    for (i = 0; i < w->num_items; i++) {
        printf("Name: %s\n", w->items[i].name);
        printf("Quantity: %d\n", w->items[i].quantity);
        printf("Price: $%.2f\n\n", w->items[i].price);
    }
}

int main() {
    Warehouse w1;
    init_warehouse(&w1);

    Item i1 = {"Laptop", 10, 1000.00};
    Item i2 = {"Phone", 20, 500.00};

    add_item(&w1, &i1);
    add_item(&w1, &i2);

    print_warehouse(&w1);

    remove_item(&w1, "Laptop");

    print_warehouse(&w1);

    return 0;
}