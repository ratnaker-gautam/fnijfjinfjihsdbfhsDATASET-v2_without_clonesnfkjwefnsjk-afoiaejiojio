//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void print_inventory() {
    printf("Welcome to the Grand Hall of Inventory!\n");
    printf("----------------------------\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d units, Price: %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
    printf("\n");
}

void add_item(char name[], int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Inventory is full!\n");
}

void remove_item(char name[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity--;
            return;
        }
    }

    printf("Error: Item not found!\n");
}

int main() {
    // Initialize the inventory
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].quantity = 0;
    }

    // Add items to the inventory
    add_item("Sword", 10, 50.0);
    add_item("Shield", 5, 20.0);
    add_item("Potion", 20, 10.0);

    // Print the inventory
    print_inventory();

    // Remove items from the inventory
    remove_item("Sword");
    remove_item("Potion");

    // Print the inventory after removing items
    print_inventory();

    return 0;
}