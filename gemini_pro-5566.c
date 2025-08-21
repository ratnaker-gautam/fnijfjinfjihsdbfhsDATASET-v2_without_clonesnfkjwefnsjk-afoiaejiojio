//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: protected
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Item;

Item inventory[MAX_ITEMS];

int num_items = 0;

void add_item(char *name, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(inventory[num_items].name, name);
    inventory[num_items].quantity = quantity;
    num_items++;
}

void remove_item(char *name, int quantity) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity -= quantity;
            if (inventory[i].quantity <= 0) {
                // Remove the item from the inventory
                for (int j = i; j < num_items - 1; j++) {
                    inventory[j] = inventory[j + 1];
                }
                num_items--;
            }
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void print_inventory() {
    int i;

    for (i = 0; i < num_items; i++) {
        printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
    }
}

int main() {
    add_item("Apple", 10);
    add_item("Banana", 20);
    add_item("Orange", 30);

    print_inventory();

    remove_item("Apple", 5);
    remove_item("Banana", 10);

    print_inventory();

    return 0;
}