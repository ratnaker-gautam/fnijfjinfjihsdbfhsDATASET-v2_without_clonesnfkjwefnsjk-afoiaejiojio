//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct item {
    char name[20];
    int quantity;
} item;

typedef struct warehouse {
    item items[MAX_ITEMS];
    int num_items;
} warehouse;

void add_item(warehouse* w, char* name, int quantity) {
    if (w->num_items < MAX_ITEMS) {
        strcpy(w->items[w->num_items].name, name);
        w->items[w->num_items].quantity = quantity;
        w->num_items++;
    } else {
        printf("Warehouse is full, cannot add item.\n");
    }
}

void remove_item(warehouse* w, char* name) {
    for (int i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            strcpy(w->items[i].name, "");
            w->items[i].quantity = 0;
            w->num_items--;
            break;
        }
    }
}

void print_items(warehouse* w) {
    printf("Warehouse Items:\n");
    for (int i = 0; i < w->num_items; i++) {
        printf("%s: %d\n", w->items[i].name, w->items[i].quantity);
    }
}

int main() {
    warehouse w;
    w.num_items = 0;

    add_item(&w, "Apples", 50);
    add_item(&w, "Bananas", 100);
    add_item(&w, "Oranges", 75);

    print_items(&w);

    remove_item(&w, "Bananas");
    print_items(&w);

    return 0;
}