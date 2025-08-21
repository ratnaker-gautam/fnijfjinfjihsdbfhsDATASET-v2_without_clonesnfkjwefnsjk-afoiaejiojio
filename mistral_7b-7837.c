//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_STOCK 999

typedef struct {
    char name[MAX_NAME_LEN + 1];
    int stock;
} Item;

Item inventory[MAX_ITEMS];

void init_inventory() {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        strcpy(inventory[i].name, "[EMPTY]");
        inventory[i].stock = 0;
    }
}

void add_item(char *name, int stock) {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory[i].name, "[EMPTY]") == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].stock = stock;
            break;
        }
    }
    if (i == MAX_ITEMS) {
        perror("Inventory full!\n");
    }
}

void remove_item(char *name) {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            strcpy(inventory[i].name, "[EMPTY]");
            inventory[i].stock = 0;
            break;
        }
    }
    if (i == MAX_ITEMS) {
        perror("Item not found!\n");
    }
}

void display_inventory() {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory[i].name, "[EMPTY]") != 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].stock);
        }
    }
}

int main() {
    init_inventory();

    add_item("Bullets", 500);
    add_item("Water", 10);
    add_item("Canned Food", 25);

    display_inventory();

    remove_item("Water");

    display_inventory();

    return 0;
}