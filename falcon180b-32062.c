//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Item;

Item inventory[MAX_ITEMS];
int numItems;

void addItem(char* name, int quantity) {
    if (numItems >= MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }
    strcpy(inventory[numItems].name, name);
    inventory[numItems].quantity = quantity;
    numItems++;
}

void removeItem(char* name) {
    int i;
    for (i = 0; i < numItems; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            numItems--;
            return;
        }
    }
    printf("Item not found!\n");
}

void displayInventory() {
    int i;
    for (i = 0; i < numItems; i++) {
        if (inventory[i].quantity > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    numItems = 0;
    addItem("Water", 50);
    addItem("Canned Food", 30);
    addItem("Ammunition", 200);
    displayInventory();
    removeItem("Canned Food");
    displayInventory();
    return 0;
}