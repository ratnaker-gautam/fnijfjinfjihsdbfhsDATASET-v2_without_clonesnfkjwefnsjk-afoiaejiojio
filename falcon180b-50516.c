//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Define the structure of the warehouse
typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

// Define the structure of the warehouse
typedef struct {
    char name[MAX_SIZE];
    int capacity;
    int num_items;
    Item items[MAX_SIZE];
} Warehouse;

// Function to initialize the warehouse
void init_warehouse(Warehouse* w) {
    strcpy(w->name, "Ada's Warehouse");
    w->capacity = 1000;
    w->num_items = 0;
}

// Function to add an item to the warehouse
void add_item(Warehouse* w, Item i) {
    if (w->num_items >= w->capacity) {
        printf("Error: Warehouse is full.\n");
        return;
    }
    strcpy(w->items[w->num_items].name, i.name);
    w->items[w->num_items].quantity = i.quantity;
    w->items[w->num_items].price = i.price;
    w->num_items++;
}

// Function to remove an item from the warehouse
void remove_item(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_items; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->num_items--;
            break;
        }
    }
}

// Function to print the contents of the warehouse
void print_warehouse(Warehouse* w) {
    printf("Warehouse Name: %s\n", w->name);
    printf("Capacity: %d items\n", w->capacity);
    printf("Number of Items: %d\n", w->num_items);
    printf("Items:\n");
    int i;
    for (i = 0; i < w->num_items; i++) {
        printf("Name: %s\n", w->items[i].name);
        printf("Quantity: %d\n", w->items[i].quantity);
        printf("Price: $%.2f\n\n", w->items[i].price);
    }
}

// Main function
int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, (Item) {"Apples", 100, 0.50});
    add_item(&w, (Item) {"Oranges", 200, 0.75});
    add_item(&w, (Item) {"Bananas", 50, 0.25});

    print_warehouse(&w);

    remove_item(&w, "Oranges");

    print_warehouse(&w);

    return 0;
}