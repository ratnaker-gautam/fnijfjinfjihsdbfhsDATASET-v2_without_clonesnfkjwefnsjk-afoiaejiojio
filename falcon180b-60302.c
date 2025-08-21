//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    int item_id;
    char item_name[50];
    int quantity;
    float price;
} item;

void add_item(item* inventory, int size, int id, char* name, int qty, float price) {
    if (size >= MAX_ITEMS) {
        printf("Inventory is full.\n");
        return;
    }

    for (int i = 0; i < size; i++) {
        if (inventory[i].item_id == id) {
            printf("Item with ID %d already exists.\n", id);
            return;
        }
    }

    inventory[size].item_id = id;
    strcpy(inventory[size].item_name, name);
    inventory[size].quantity = qty;
    inventory[size].price = price;
    size++;
}

void remove_item(item* inventory, int size, int id) {
    for (int i = 0; i < size; i++) {
        if (inventory[i].item_id == id) {
            for (int j = i; j < size - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            size--;
            break;
        }
    }
}

void display_inventory(item* inventory, int size) {
    printf("\nInventory:\n");
    printf("ID\tName\tQuantity\tPrice\n");

    for (int i = 0; i < size; i++) {
        printf("%d\t%s\t%d\t%.2f\n", inventory[i].item_id, inventory[i].item_name, inventory[i].quantity, inventory[i].price);
    }
}

void main() {
    item inventory[MAX_ITEMS];
    int size = 0;

    add_item(inventory, size, 1, "Apple", 100, 0.5);
    add_item(inventory, size, 2, "Banana", 50, 0.3);
    add_item(inventory, size, 3, "Orange", 25, 0.4);

    display_inventory(inventory, size);

    remove_item(inventory, size, 1);

    display_inventory(inventory, size);
}