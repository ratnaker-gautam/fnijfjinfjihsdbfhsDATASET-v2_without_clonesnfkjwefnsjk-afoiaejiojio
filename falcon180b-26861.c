//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be stored in the inventory
#define MAX_INVENTORY_SIZE 20

typedef struct {
    char name[50];
    int quantity;
} Item;

// Define the player's inventory
Item inventory[MAX_INVENTORY_SIZE];
int inventory_size = 0;

// Function to add an item to the player's inventory
void add_item(char* name, int quantity) {
    if (inventory_size >= MAX_INVENTORY_SIZE) {
        printf("Inventory is full.\n");
        return;
    }
    strcpy(inventory[inventory_size].name, name);
    inventory[inventory_size].quantity = quantity;
    inventory_size++;
}

// Function to remove an item from the player's inventory
void remove_item(char* name) {
    int i;
    for (i = 0; i < inventory_size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i] = inventory[--inventory_size];
            return;
        }
    }
    printf("Item not found in inventory.\n");
}

// Function to display the player's inventory
void display_inventory() {
    printf("Inventory:\n");
    if (inventory_size == 0) {
        printf("Empty\n");
    } else {
        int i;
        for (i = 0; i < inventory_size; i++) {
            printf("%s - %d\n", inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    add_item("Water Bottle", 5);
    add_item("Canned Food", 3);
    add_item("First Aid Kit", 1);
    display_inventory();
    remove_item("Water Bottle");
    display_inventory();
    return 0;
}