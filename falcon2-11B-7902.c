//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME 50
#define MAX_ITEM_PRICE 10

typedef struct {
    char name[MAX_ITEM_NAME];
    int price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Warehouse;

int add_item(Warehouse *w, char *name, int price) {
    if (w->num_items >= MAX_ITEMS) {
        return -1;
    }
    strcpy(w->items[w->num_items].name, name);
    w->items[w->num_items].price = price;
    w->num_items++;
    return 0;
}

int remove_item(Warehouse *w, char *name) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            for (int j = i; j < w->num_items - 1; j++) {
                w->items[j] = w->items[j + 1];
            }
            w->num_items--;
            return 0;
        }
    }
    return -1;
}

int search_item(Warehouse *w, char *name) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    Warehouse w;
    w.num_items = 0;
    add_item(&w, "chair", 100);
    add_item(&w, "table", 200);
    add_item(&w, "sofa", 300);
    add_item(&w, "pencil", 1);
    add_item(&w, "pen", 2);
    add_item(&w, "book", 5);
    remove_item(&w, "book");
    remove_item(&w, "sofa");
    printf("Removed %s and %s.\n", w.items[0].name, w.items[1].name);
    search_item(&w, "book");
    printf("Item found at index %d.\n", w.items[search_item(&w, "book")].price);
    return 0;
}