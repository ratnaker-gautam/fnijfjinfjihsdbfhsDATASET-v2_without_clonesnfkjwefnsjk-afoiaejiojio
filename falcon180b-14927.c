//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

struct item {
    char name[MAX_SIZE];
    int quantity;
    int price;
};

struct warehouse {
    char name[MAX_SIZE];
    int size;
    struct item *items;
};

struct warehouse create_warehouse(char *name, int size) {
    struct warehouse w;
    strcpy(w.name, name);
    w.size = size;
    w.items = (struct item *)malloc(sizeof(struct item) * size);
    return w;
}

void add_item(struct warehouse *w, char *name, int quantity, int price) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].quantity += quantity;
            return;
        }
    }
    if (w->size == MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(w->items[w->size].name, name);
    w->items[w->size].quantity = quantity;
    w->items[w->size].price = price;
    w->size++;
}

void remove_item(struct warehouse *w, char *name, int quantity) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].quantity -= quantity;
            if (w->items[i].quantity == 0) {
                memmove(&w->items[i], &w->items[i+1], sizeof(struct item) * (w->size - i - 1));
                w->size--;
            }
            return;
        }
    }
    printf("Item not found.\n");
}

void display_items(struct warehouse *w) {
    int i;
    for (i = 0; i < w->size; i++) {
        printf("%s %d $%d\n", w->items[i].name, w->items[i].quantity, w->items[i].price);
    }
}

void main() {
    struct warehouse w1 = create_warehouse("Warehouse 1", 0);
    add_item(&w1, "Apples", 100, 10);
    add_item(&w1, "Oranges", 50, 5);
    display_items(&w1);
    remove_item(&w1, "Apples", 20);
    display_items(&w1);
}