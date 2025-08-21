//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

struct item {
    char name[MAX_NAME_LENGTH];
    int quantity;
};

void add_item(struct item* inventory, int count, char* name, int quantity) {
    for (int i = 0; i < count; i++) {
        strcpy(inventory[i].name, name);
        inventory[i].quantity = quantity;
    }
}

void display_inventory(struct item* inventory, int count) {
    printf("Inventory:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
    }
}

void update_quantity(struct item* inventory, int count, char* name, int quantity) {
    for (int i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity += quantity;
            printf("%s quantity updated to %d\n", name, inventory[i].quantity);
            return;
        }
    }
    printf("Item not found\n");
}

void remove_item(struct item* inventory, int* count, char* name) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            for (int j = i; j < *count - 1; j++) {
                strcpy(inventory[j].name, inventory[j + 1].name);
                inventory[j].quantity = inventory[j + 1].quantity;
            }
            (*count)--;
            printf("%s removed from inventory\n", name);
            return;
        }
    }
    printf("Item not found\n");
}

int main() {
    struct item inventory[MAX_ITEMS];
    int count = 0;

    add_item(inventory, 3, "Apples", 100);
    add_item(inventory, 3, "Oranges", 200);
    add_item(inventory, 3, "Bananas", 300);

    display_inventory(inventory, count);

    update_quantity(inventory, count, "Apples", 50);

    display_inventory(inventory, count);

    remove_item(inventory, &count, "Oranges");

    display_inventory(inventory, count);

    return 0;
}