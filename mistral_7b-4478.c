//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM 50
#define MIN_FOOD 10
#define MIN_WATER 20
#define MIN_AMMO 10

typedef struct {
    char name[20];
    int quantity;
} Item;

Item inventory[MAX_ITEM];
int num_items = 0;

void add_item(char *name, int quantity) {
    if (num_items < MAX_ITEM) {
        strcpy(inventory[num_items].name, name);
        inventory[num_items].quantity = quantity;
        num_items++;
    } else {
        printf("Inventory is full.\n");
    }
}

void remove_item(char *name) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            if (inventory[i].quantity > 0) {
                inventory[i].quantity--;
                printf("%d %s removed from inventory.\n", inventory[i].quantity, name);
            } else {
                printf("%s not found or quantity is zero.\n", name);
            }
            return;
        }
    }
    printf("%s not found in inventory.\n", name);
}

void display_inventory() {
    printf("\nCurrent Inventory:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d %s\n", inventory[i].quantity, inventory[i].name);
    }
}

void check_survival() {
    int food = 0;
    int water = 0;
    int ammo = 0;

    for (int i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, "Food") == 0) {
            food += inventory[i].quantity;
        } else if (strcmp(inventory[i].name, "Water") == 0) {
            water += inventory[i].quantity;
        } else if (strcmp(inventory[i].name, "Ammo") == 0) {
            ammo += inventory[i].quantity;
        }
    }

    if (food < MIN_FOOD || water < MIN_WATER || ammo < MIN_AMMO) {
        printf("\nYou are running low on supplies. Better restock!\n");
    }
}

int main() {
    add_item("Food", 20);
    add_item("Water", 30);
    add_item("Ammo", 15);

    display_inventory();
    check_survival();

    remove_item("Food");
    remove_item("Water");
    remove_item("Ammo");

    display_inventory();
    check_survival();

    return 0;
}