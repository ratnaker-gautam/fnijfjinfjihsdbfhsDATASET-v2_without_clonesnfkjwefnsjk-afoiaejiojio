//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void display_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s - %d - $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void add_item(char name[], int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot found, expand the inventory
    printf("Error: Inventory full!\n");
}

void remove_item(char name[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity--;
            if (items[i].quantity == 0) {
                items[i].quantity = 0;
            }
            return;
        }
    }

    // Item not found
    printf("Error: Item not found!\n");
}

int main() {
    // Initialize the inventory
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].quantity = 0;
    }

    // Add items
    add_item("Water", 10, 2.0);
    add_item("Food", 5, 3.0);
    add_item("Medications", 2, 4.0);

    // Display items
    display_items();

    // Remove items
    remove_item("Food");

    // Display items after removal
    display_items();

    return 0;
}