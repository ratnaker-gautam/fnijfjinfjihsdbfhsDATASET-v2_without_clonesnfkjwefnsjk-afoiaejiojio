//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 100

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int num_items;
} Warehouse;

Warehouse* create_warehouse() {
    Warehouse* w = (Warehouse*)malloc(sizeof(Warehouse));
    if (w == NULL) {
        printf("Error: Failed to create warehouse\n");
        exit(1);
    }
    w->num_items = 0;
    return w;
}

void add_item(Warehouse* w, char* name, int quantity) {
    if (w->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full\n");
        return;
    }
    strcpy(w->items[w->num_items].name, name);
    w->items[w->num_items].quantity = quantity;
    w->num_items++;
}

void remove_item(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->num_items--;
            while (i < w->num_items) {
                w->items[i] = w->items[i+1];
                i++;
            }
            break;
        }
    }
}

void print_warehouse(Warehouse* w) {
    int i;
    printf("Warehouse contents:\n");
    for (i = 0; i < w->num_items; i++) {
        printf("%s: %d\n", w->items[i].name, w->items[i].quantity);
    }
}

int main() {
    Warehouse* w = create_warehouse();
    add_item(w, "Apples", 100);
    add_item(w, "Oranges", 200);
    add_item(w, "Bananas", 300);
    print_warehouse(w);
    remove_item(w, "Apples");
    print_warehouse(w);
    return 0;
}