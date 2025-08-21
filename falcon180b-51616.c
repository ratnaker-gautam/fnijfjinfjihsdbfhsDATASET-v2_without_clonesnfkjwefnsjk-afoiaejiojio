//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be stored in the warehouse
#define MAX_ITEMS 100

// Define the structure of an item in the warehouse
typedef struct {
    int id;
    char name[50];
    int quantity;
} Item;

// Define the structure of the warehouse
typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Warehouse;

// Function to initialize the warehouse
void init_warehouse(Warehouse* w) {
    w->num_items = 0;
}

// Function to add an item to the warehouse
void add_item(Warehouse* w, int id, char* name, int quantity) {
    if (w->num_items >= MAX_ITEMS) {
        printf("Warehouse is full. Cannot add item.\n");
        return;
    }

    Item i = {id, name, quantity};
    w->items[w->num_items++] = i;
}

// Function to remove an item from the warehouse
void remove_item(Warehouse* w, int id) {
    for (int i = 0; i < w->num_items; i++) {
        if (w->items[i].id == id) {
            w->num_items--;
            for (int j = i; j < w->num_items; j++) {
                w->items[j] = w->items[j+1];
            }
            break;
        }
    }
}

// Function to display the contents of the warehouse
void display_warehouse(Warehouse* w) {
    printf("ID\tName\tQuantity\n");
    for (int i = 0; i < w->num_items; i++) {
        printf("%d\t%s\t%d\n", w->items[i].id, w->items[i].name, w->items[i].quantity);
    }
}

// Main function
int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, 1, "Apples", 100);
    add_item(&w, 2, "Oranges", 200);
    add_item(&w, 3, "Bananas", 300);

    display_warehouse(&w);

    remove_item(&w, 2);

    display_warehouse(&w);

    return 0;
}