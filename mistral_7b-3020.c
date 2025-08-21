//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Item;

Item inventory[MAX_ITEMS];

void add_item(char *name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i].quantity == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].quantity = quantity;
            break;
        }
    }
}

void remove_item(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            break;
        }
    }
}

void print_inventory() {
    printf("*********************************\n");
    printf("*         Product Inventory       *\n");
    printf("*********************************\n");
    printf("ID\tName\t\tQuantity\n");

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i].quantity > 0) {
            printf("%d\t%s\t%d\n", i + 1, inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    add_item("Apple", 10);
    add_item("Banana", 5);
    add_item("Orange", 7);

    print_inventory();

    remove_item("Banana");

    print_inventory();

    return 0;
}