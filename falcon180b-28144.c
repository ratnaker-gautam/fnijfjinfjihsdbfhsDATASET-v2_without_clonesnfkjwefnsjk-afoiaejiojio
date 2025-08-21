//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// define the maximum number of items that can be stored in the warehouse
#define MAX_ITEMS 100

// define the structure of an item in the warehouse
typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Item;

// initialize the warehouse with empty items
Item warehouse[MAX_ITEMS] = {{0, "", 0, 0.0}};

// function to add an item to the warehouse
void add_item(Item* item) {
    // check if there is space in the warehouse
    if (warehouse[MAX_ITEMS - 1].id!= 0) {
        printf("Warehouse is full.\n");
        return;
    }

    // add the item to the end of the warehouse
    memcpy(&warehouse[MAX_ITEMS - 1], item, sizeof(Item));
}

// function to remove an item from the warehouse
void remove_item(int id) {
    // search for the item in the warehouse
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (warehouse[i].id == id) {
            // remove the item from the warehouse
            memset(&warehouse[i], 0, sizeof(Item));
            printf("Item removed from warehouse.\n");
            return;
        }
    }

    // item not found in the warehouse
    printf("Item not found in warehouse.\n");
}

// function to display the contents of the warehouse
void display_warehouse() {
    // loop through all items in the warehouse
    for (int i = 0; i < MAX_ITEMS; i++) {
        // check if the item is empty
        if (warehouse[i].id == 0) {
            continue;
        }

        // display the item details
        printf("ID: %d\nName: %s\nQuantity: %d\nPrice: $%.2f\n\n",
               warehouse[i].id, warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
    }
}

// main function
int main() {
    // initialize the random number generator
    srand(time(NULL));

    // generate a random item to add to the warehouse
    Item item = {rand() % 1000, "", rand() % 100, (float)rand() / RAND_MAX * 1000.0};

    // add the item to the warehouse
    add_item(&item);

    // display the contents of the warehouse
    display_warehouse();

    // generate a random item ID to remove from the warehouse
    int id = rand() % 1000;

    // remove the item from the warehouse
    remove_item(id);

    // display the contents of the warehouse
    display_warehouse();

    return 0;
}