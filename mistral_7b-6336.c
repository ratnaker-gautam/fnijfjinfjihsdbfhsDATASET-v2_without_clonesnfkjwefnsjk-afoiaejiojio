//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_BIN_NUMBER 10
#define MAX_BIN_SIZE 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int bin_number;
    int qty;
} Item;

Item inventory[MAX_ITEMS];
int num_items = 0;

void init_warehouse() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        inventory[i].bin_number = -1;
        inventory[i].qty = 0;
    }
}

void add_item(const char *name) {
    if (num_items >= MAX_ITEMS) {
        printf("Warehouse is full!\n");
        return;
    }

    strcpy(inventory[num_items].name, name);
    inventory[num_items].bin_number = -1;
    inventory[num_items].qty = 0;
    num_items++;
}

void assign_bin(int item_index, int bin_number) {
    if (inventory[item_index].bin_number != -1) {
        printf("Bin %d is already assigned to item %s\n", bin_number, inventory[item_index].name);
        return;
    }

    inventory[item_index].bin_number = bin_number;
}

void print_inventory() {
    printf("\nCurrent Inventory:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s (Bin %d) - %d units\n", inventory[i].name, inventory[i].bin_number, inventory[i].qty);
    }
}

int main() {
    init_warehouse();

    printf("\n===== Happy Warehouse Management System =====\n");

    add_item("Apple");
    add_item("Banana");
    add_item("Orange");

    int apple_index = 0;
    int banana_index = 1;
    int orange_index = 2;

    assign_bin(apple_index, 1);
    assign_bin(banana_index, 2);
    assign_bin(orange_index, 3);

    print_inventory();

    inventory[apple_index].qty += 10;
    printf("\nAdded 10 units of Apple.\n");
    print_inventory();

    inventory[banana_index].qty -= 5;
    printf("\nRemoved 5 units of Banana.\n");
    print_inventory();

    return 0;
}