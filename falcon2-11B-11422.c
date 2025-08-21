//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct item {
    char* name;
    int quantity;
};

struct warehouse {
    char* name;
    int size;
    struct item* items;
};

void add_item(struct warehouse* w, char* name, int quantity) {
    struct item* new_item = malloc(sizeof(struct item));
    new_item->name = name;
    new_item->quantity = quantity;
    w->items = realloc(w->items, (w->size + 1) * sizeof(struct item));
    w->items[w->size] = *new_item;
    w->size++;
}

void remove_item(struct warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->size--;
            w->items = realloc(w->items, (w->size) * sizeof(struct item));
            break;
        }
    }
}

void print_warehouse(struct warehouse* w) {
    int i;
    printf("Warehouse: %s\n", w->name);
    printf("Size: %d\n", w->size);
    for (i = 0; i < w->size; i++) {
        printf("Item: %s (%d)\n", w->items[i].name, w->items[i].quantity);
    }
}

int main() {
    struct warehouse* w = malloc(sizeof(struct warehouse));
    w->name = "Survival Warehouse";
    w->size = 0;
    w->items = NULL;

    add_item(w, "Water", 1000);
    add_item(w, "Food", 500);
    add_item(w, "Medicine", 250);

    printf("Items in Warehouse:\n");
    print_warehouse(w);

    remove_item(w, "Water");

    printf("\nItems in Warehouse:\n");
    print_warehouse(w);

    return 0;
}