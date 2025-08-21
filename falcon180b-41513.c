//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 1000 // maximum number of items that can be stored in the warehouse

// structure to represent an item in the warehouse
typedef struct {
    int id;
    char name[50];
    int quantity;
} Item;

// structure to represent the warehouse
typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int num_items; // number of items currently in the warehouse
} Warehouse;

// function to initialize the warehouse
void init_warehouse(Warehouse* w) {
    w->num_items = 0;
}

// function to add an item to the warehouse
void add_item(Warehouse* w, int id, char* name, int quantity) {
    if (w->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full. Cannot add item.\n");
        return;
    }

    Item i = {id, name, quantity};
    w->items[w->num_items++] = i;
}

// function to remove an item from the warehouse
void remove_item(Warehouse* w, int id) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (w->items[i].id == id) {
            w->num_items--;
            break;
        }
    }

    if (i >= w->num_items) {
        printf("Error: Item not found in warehouse.\n");
    }
}

// function to print the contents of the warehouse
void print_warehouse(Warehouse* w) {
    printf("Warehouse contents:\n");
    printf("ID\tName\tQuantity\n");

    int i;
    for (i = 0; i < w->num_items; i++) {
        printf("%d\t%s\t%d\n", w->items[i].id, w->items[i].name, w->items[i].quantity);
    }
}

// main function
int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, 1, "Apples", 100);
    add_item(&w, 2, "Oranges", 200);
    add_item(&w, 3, "Bananas", 300);

    print_warehouse(&w);

    remove_item(&w, 2);

    print_warehouse(&w);

    return 0;
}