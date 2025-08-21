//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100 // max number of items in the warehouse

// define the structure of each item in the warehouse
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

// define the structure of the warehouse
typedef struct {
    Item items[MAX_SIZE];
    int num_items;
} Warehouse;

// function to initialize the warehouse with default values
void init_warehouse(Warehouse *w) {
    w->num_items = 0;
}

// function to add an item to the warehouse
void add_item(Warehouse *w, char *name, int quantity, float price) {
    if (w->num_items >= MAX_SIZE) {
        printf("Error: Warehouse is full!\n");
        return;
    }

    strcpy(w->items[w->num_items].name, name);
    w->items[w->num_items].quantity = quantity;
    w->items[w->num_items].price = price;

    w->num_items++;
}

// function to remove an item from the warehouse
void remove_item(Warehouse *w, char *name) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->num_items--;
            break;
        }
    }
}

// function to search for an item in the warehouse
int search_item(Warehouse *w, char *name) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// function to print the contents of the warehouse
void print_warehouse(Warehouse *w) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        printf("%s - %d in stock - $%.2f each\n", w->items[i].name, w->items[i].quantity, w->items[i].price);
    }
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, "Apples", 100, 0.50);
    add_item(&w, "Oranges", 50, 0.75);
    add_item(&w, "Bananas", 25, 0.25);

    print_warehouse(&w);

    remove_item(&w, "Oranges");

    print_warehouse(&w);

    int index = search_item(&w, "Bananas");
    if (index!= -1) {
        printf("Found Bananas at index %d\n", index);
    } else {
        printf("Bananas not found\n");
    }

    return 0;
}