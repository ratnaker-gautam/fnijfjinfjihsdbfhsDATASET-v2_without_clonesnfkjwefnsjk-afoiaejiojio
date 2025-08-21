//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[32];
    int quantity;
    int weight;
    int value;
} item_t;

item_t inventory[MAX_ITEMS];
int num_items = 0;

void add_item(item_t* item) {
    if (num_items >= MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }
    memcpy(&inventory[num_items], item, sizeof(item_t));
    num_items++;
}

void remove_item(int index) {
    if (index >= num_items) {
        printf("Index out of bounds!\n");
        return;
    }
    num_items--;
    for (int i = index; i < num_items; i++) {
        memcpy(&inventory[i], &inventory[i+1], sizeof(item_t));
    }
}

void print_inventory() {
    for (int i = 0; i < num_items; i++) {
        printf("%s (%d) - Weight: %d - Value: %d\n", inventory[i].name, inventory[i].quantity, inventory[i].weight, inventory[i].value);
    }
}

int main() {
    //initialize inventory
    item_t water = {"Water", 10, 1, 5};
    item_t food = {"Food", 5, 2, 10};
    item_t ammo = {"Ammo", 20, 1, 20};
    add_item(&water);
    add_item(&food);
    add_item(&ammo);

    //print inventory
    print_inventory();

    //remove item
    remove_item(1);

    //print inventory
    print_inventory();

    return 0;
}