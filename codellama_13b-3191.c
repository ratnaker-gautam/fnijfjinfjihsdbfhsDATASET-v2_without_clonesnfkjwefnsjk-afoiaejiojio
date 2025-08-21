//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 20

struct Item {
    char name[MAX_NAME_LEN];
    int quantity;
};

struct Warehouse {
    struct Item items[MAX_ITEMS];
    int num_items;
};

void add_item(struct Warehouse *wh, char *name, int quantity) {
    if (wh->num_items < MAX_ITEMS) {
        strcpy(wh->items[wh->num_items].name, name);
        wh->items[wh->num_items].quantity = quantity;
        wh->num_items++;
    } else {
        printf("Warehouse is full, cannot add item %s.\n", name);
    }
}

void remove_item(struct Warehouse *wh, char *name) {
    for (int i = 0; i < wh->num_items; i++) {
        if (strcmp(wh->items[i].name, name) == 0) {
            wh->items[i].quantity--;
            if (wh->items[i].quantity == 0) {
                wh->num_items--;
                for (int j = i; j < wh->num_items; j++) {
                    wh->items[j] = wh->items[j + 1];
                }
            }
            break;
        }
    }
}

void print_warehouse(struct Warehouse *wh) {
    printf("Warehouse: \n");
    for (int i = 0; i < wh->num_items; i++) {
        printf("%s: %d\n", wh->items[i].name, wh->items[i].quantity);
    }
}

int main() {
    struct Warehouse wh;
    wh.num_items = 0;

    add_item(&wh, "Apples", 5);
    add_item(&wh, "Bananas", 10);
    add_item(&wh, "Oranges", 15);
    add_item(&wh, "Apples", 5);

    remove_item(&wh, "Oranges");
    remove_item(&wh, "Bananas");

    print_warehouse(&wh);

    return 0;
}