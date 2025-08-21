//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Item;

Item inventory[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int quantity, float price) {
    if (num_items == MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(inventory[num_items].name, name);
    inventory[num_items].quantity = quantity;
    inventory[num_items].price = price;
    num_items++;
}

void remove_item(char *name, int quantity) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            if (inventory[i].quantity < quantity) {
                printf("Error: Not enough items in stock.\n");
                return;
            }

            inventory[i].quantity -= quantity;

            if (inventory[i].quantity == 0) {
                num_items--;

                for (int j = i; j < num_items; j++) {
                    inventory[j] = inventory[j + 1];
                }
            }

            return;
        }
    }

    printf("Error: Item not found.\n");
}

void print_inventory() {
    int i;

    printf("Inventory:\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("| Name | Quantity | Price |\n");
    printf("--------------------------------------------------------------------------------\n");

    for (i = 0; i < num_items; i++) {
        printf("| %s | %d | %.2f |\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }

    printf("--------------------------------------------------------------------------------\n");
}

int main() {
    add_item("Apple", 100, 1.00);
    add_item("Orange", 50, 1.50);
    add_item("Banana", 25, 2.00);
    add_item("Grape", 20, 2.50);
    add_item("Strawberry", 15, 3.00);

    print_inventory();

    remove_item("Apple", 25);
    remove_item("Orange", 10);
    remove_item("Strawberry", 5);

    print_inventory();

    return 0;
}