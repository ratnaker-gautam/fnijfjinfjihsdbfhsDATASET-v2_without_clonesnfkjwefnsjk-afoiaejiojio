//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_CAPACITY 1000
#define MAX_NUM_ITEMS 100

// Define the structure of an item in the warehouse
typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Item;

// Define the structure of a warehouse
typedef struct {
    int num_items;
    Item items[MAX_NUM_ITEMS];
} Warehouse;

// Function to initialize a warehouse
void init_warehouse(Warehouse* w) {
    w->num_items = 0;
}

// Function to add an item to the warehouse
void add_item(Warehouse* w, int id, char* name, int quantity, float price) {
    if (w->num_items >= MAX_NUM_ITEMS) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Item item = {id, name, quantity, price};
    w->items[w->num_items++] = item;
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

// Function to update the quantity of an item in the warehouse
void update_item_quantity(Warehouse* w, int id, int quantity) {
    for (int i = 0; i < w->num_items; i++) {
        if (w->items[i].id == id) {
            w->items[i].quantity = quantity;
            break;
        }
    }
}

// Function to display the contents of the warehouse
void display_warehouse(Warehouse* w) {
    printf("Warehouse Contents:\n");
    for (int i = 0; i < w->num_items; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: $%f\n", w->items[i].id, w->items[i].name, w->items[i].quantity, w->items[i].price);
    }
}

// Main function
int main() {
    Warehouse w;
    init_warehouse(&w);

    add_item(&w, 1, "Apples", 1000, 0.50);
    add_item(&w, 2, "Oranges", 500, 0.75);
    add_item(&w, 3, "Bananas", 2000, 0.25);

    display_warehouse(&w);

    update_item_quantity(&w, 1, 800);
    update_item_quantity(&w, 2, 400);

    display_warehouse(&w);

    remove_item(&w, 3);

    display_warehouse(&w);

    return 0;
}