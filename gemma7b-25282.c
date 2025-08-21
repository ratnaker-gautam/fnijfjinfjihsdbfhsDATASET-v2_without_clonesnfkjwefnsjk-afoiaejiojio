//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_Inventory_SIZE 10

typedef struct Item {
    char name[20];
    int quantity;
    int weight;
} Item;

Item inventory[MAX_Inventory_SIZE];

void display_inventory() {
    int i = 0;
    printf("Your Inventory:\n");
    for (i = 0; inventory[i].name[0] != '\0'; i++) {
        printf("%s (%d) - Weight: %d\n", inventory[i].name, inventory[i].quantity, inventory[i].weight);
    }
}

void add_item(char name, int quantity, int weight) {
    int i = 0;
    for (i = 0; inventory[i].name[0] != '\0'; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity++;
            return;
        }
    }

    Item new_item;
    strcpy(new_item.name, name);
    new_item.quantity = quantity;
    new_item.weight = weight;

    int j = MAX_Inventory_SIZE - 1;
    while (inventory[j].name[0] != '\0') {
        j--;
    }

    inventory[j] = new_item;
}

int main() {
    add_item("Sword", 1, 5);
    add_item("Shield", 1, 2);
    add_item("Healing Potion", 5, 1);

    display_inventory();

    return 0;
}