//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Linus Torvalds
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
    Item items[MAX_SIZE];
    int size;
} Warehouse;

void init_warehouse(Warehouse* w) {
    memset(w, 0, sizeof(Warehouse));
}

void add_item(Warehouse* w, const char* name, int quantity, float price) {
    if (w->size >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }

    strcpy(w->items[w->size].name, name);
    w->items[w->size].quantity = quantity;
    w->items[w->size].price = price;

    w->size++;
}

void print_item(const Item* item) {
    printf("Name: %s\n", item->name);
    printf("Quantity: %d\n", item->quantity);
    printf("Price: $%.2f\n", item->price);
}

void print_warehouse(const Warehouse* w) {
    printf("Warehouse:\n");
    for (int i = 0; i < w->size; i++) {
        print_item(&w->items[i]);
    }
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, "Apples", 100, 0.50);
    add_item(&w, "Oranges", 50, 0.75);
    add_item(&w, "Bananas", 25, 0.25);

    print_warehouse(&w);

    return 0;
}