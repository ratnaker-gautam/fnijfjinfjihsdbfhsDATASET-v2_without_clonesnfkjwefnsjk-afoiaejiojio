//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
} item;

typedef struct {
    item items[MAX_SIZE];
    int count;
} warehouse;

warehouse* create_warehouse() {
    warehouse* new_warehouse = (warehouse*) malloc(sizeof(warehouse));
    if (new_warehouse == NULL) {
        printf("Failed to create new warehouse.\n");
        return NULL;
    }
    new_warehouse->count = 0;
    return new_warehouse;
}

void add_item(warehouse* w, const char* name, int quantity) {
    if (w == NULL) {
        printf("Failed to add item to the warehouse.\n");
        return;
    }
    item new_item = { name, quantity };
    if (w->count >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    for (int i = 0; i < w->count; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            printf("Item already exists in the warehouse.\n");
            return;
        }
    }
    w->items[w->count++] = new_item;
    printf("Item '%s' added to the warehouse.\n", name);
}

void search_item(warehouse* w, const char* name) {
    if (w == NULL) {
        printf("Failed to search item in the warehouse.\n");
        return;
    }
    for (int i = 0; i < w->count; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            printf("Item '%s' found in the warehouse.\n", name);
            return;
        }
    }
    printf("Item not found in the warehouse.\n");
}

void remove_item(warehouse* w, const char* name) {
    if (w == NULL) {
        printf("Failed to remove item from the warehouse.\n");
        return;
    }
    for (int i = 0; i < w->count; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            for (int j = i; j < w->count - 1; j++) {
                w->items[j] = w->items[j + 1];
            }
            w->count--;
            printf("Item '%s' removed from the warehouse.\n", name);
            return;
        }
    }
    printf("Item not found in the warehouse.\n");
}

int main() {
    warehouse* w = create_warehouse();
    if (w == NULL) {
        return 1;
    }

    add_item(w, "Pencil", 10);
    add_item(w, "Pen", 5);
    add_item(w, "Eraser", 3);

    search_item(w, "Pen");
    search_item(w, "Pencil");
    search_item(w, "Eraser");

    remove_item(w, "Pen");
    remove_item(w, "Eraser");

    search_item(w, "Pen");
    search_item(w, "Eraser");

    free(w);
    return 0;
}