//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

Item inventory[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int quantity, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(inventory[num_items].name, name);
    inventory[num_items].quantity = quantity;
    inventory[num_items].price = price;
    num_items++;
}

void remove_item(char *name) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    if (i == num_items) {
        printf("Error: Item not found.\n");
        return;
    }

    for (i = i + 1; i < num_items; i++) {
        inventory[i - 1] = inventory[i];
    }

    num_items--;
}

void print_inventory() {
    int i;

    printf("Inventory:\n");
    for (i = 0; i < num_items; i++) {
        printf("  %s: %d @ %.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    add_item("Ale", 10, 2.50);
    add_item("Bread", 5, 1.00);
    add_item("Cheese", 3, 3.00);
    add_item("Meat", 2, 4.00);
    add_item("Wine", 5, 3.50);

    print_inventory();

    remove_item("Cheese");

    print_inventory();

    return 0;
}