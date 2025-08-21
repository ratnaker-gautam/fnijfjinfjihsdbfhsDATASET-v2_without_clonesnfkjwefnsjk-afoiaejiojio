//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int num_items;
} Warehouse;

void init_warehouse(Warehouse* w) {
    w->num_items = 0;
}

bool add_item(Warehouse* w, const char* name, int quantity, float price) {
    if (w->num_items >= MAX_SIZE) {
        return false;
    }

    strncpy(w->items[w->num_items].name, name, MAX_SIZE-1);
    w->items[w->num_items].quantity = quantity;
    w->items[w->num_items].price = price;

    w->num_items++;

    return true;
}

void print_items(Warehouse* w) {
    for (int i = 0; i < w->num_items; i++) {
        printf("Name: %s, Quantity: %d, Price: $%.2f\n", w->items[i].name, w->items[i].quantity, w->items[i].price);
    }
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, "Apples", 100, 0.50);
    add_item(&w, "Bananas", 50, 0.25);
    add_item(&w, "Oranges", 25, 0.75);

    print_items(&w);

    return 0;
}