//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[MAX_SIZE];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int size;
} Warehouse;

void init_warehouse(Warehouse *w) {
    w->size = 0;
}

void add_item(Warehouse *w, Item i) {
    if (w->size >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    w->items[w->size++] = i;
}

void remove_item(Warehouse *w, int id) {
    for (int i = 0; i < w->size; i++) {
        if (w->items[i].id == id) {
            w->size--;
            for (int j = i; j < w->size; j++) {
                w->items[j] = w->items[j + 1];
            }
            return;
        }
    }
    printf("Item not found.\n");
}

void display_items(Warehouse *w) {
    if (w->size == 0) {
        printf("Warehouse is empty.\n");
        return;
    }
    for (int i = 0; i < w->size; i++) {
        printf("%d. %s - %d\n", w->items[i].id, w->items[i].name, w->items[i].quantity);
    }
}

void main() {
    Warehouse w;
    init_warehouse(&w);
    add_item(&w, (Item) { 1, "Apples", 100 });
    add_item(&w, (Item) { 2, "Oranges", 200 });
    display_items(&w);
    remove_item(&w, 1);
    display_items(&w);
}