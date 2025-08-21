//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    int location;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int num_items;
} Warehouse;

void init_warehouse(Warehouse* w) {
    w->num_items = 0;
}

int add_item(Warehouse* w, char* name, int quantity) {
    if (w->num_items >= MAX_SIZE) {
        printf("Error: Warehouse is full.\n");
        return -1;
    }

    Item* item = &w->items[w->num_items];
    strcpy(item->name, name);
    item->quantity = quantity;
    item->location = -1;

    w->num_items++;
    return 0;
}

int remove_item(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].location = -1;
            return 0;
        }
    }

    printf("Error: Item not found.\n");
    return -1;
}

int move_item(Warehouse* w, char* name, int location) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].location = location;
            return 0;
        }
    }

    printf("Error: Item not found.\n");
    return -1;
}

int display_warehouse(Warehouse* w) {
    printf("Warehouse Inventory:\n");
    printf("---------------------\n");
    printf("Item Name\tQuantity\tLocation\n");

    int i;
    for (i = 0; i < w->num_items; i++) {
        printf("%s\t%d\t%d\n", w->items[i].name, w->items[i].quantity, w->items[i].location);
    }

    printf("\n");
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, "Romeo's Sword", 1);
    add_item(&w, "Juliet's Dress", 3);
    add_item(&w, "Capulet's Wine", 10);

    display_warehouse(&w);

    remove_item(&w, "Romeo's Sword");

    display_warehouse(&w);

    move_item(&w, "Juliet's Dress", 2);

    display_warehouse(&w);

    return 0;
}