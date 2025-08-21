//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Item;

Item inventory[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int quantity) {
    if (num_items == MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }

    strcpy(inventory[num_items].name, name);
    inventory[num_items].quantity = quantity;
    num_items++;
}

void remove_item(char *name) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i] = inventory[num_items - 1];
            num_items--;
            return;
        }
    }

    printf("Item not found!\n");
}

void print_inventory() {
    for (int i = 0; i < num_items; i++) {
        printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
    }
}

int main() {
    add_item("Apples", 10);
    add_item("Bananas", 20);
    add_item("Oranges", 30);
    print_inventory();

    remove_item("Apples");
    print_inventory();

    return 0;
}