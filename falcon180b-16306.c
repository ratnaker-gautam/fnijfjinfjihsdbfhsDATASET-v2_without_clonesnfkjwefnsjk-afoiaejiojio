//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 1000

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
    double price;
} Item;

Item inventory[MAX_ITEMS];
int numItems = 0;

void addItem(char* name, int quantity, double price) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strncpy(inventory[numItems].name, name, MAX_ITEM_NAME_LENGTH);
    inventory[numItems].quantity = quantity;
    inventory[numItems].price = price;

    numItems++;

    printf("Item added successfully.\n");
}

void removeItem(int index) {
    if (index >= numItems || index < 0) {
        printf("Error: Invalid item index.\n");
        return;
    }

    numItems--;

    printf("Item removed successfully.\n");
}

void updateItemQuantity(int index, int newQuantity) {
    if (index >= numItems || index < 0) {
        printf("Error: Invalid item index.\n");
        return;
    }

    inventory[index].quantity = newQuantity;

    printf("Item quantity updated successfully.\n");
}

void displayInventory() {
    printf("Item Name\tQuantity\tPrice\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s\t%d\t%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    addItem("Widget", 100, 5.99);
    addItem("Gizmo", 50, 9.99);
    displayInventory();
    removeItem(0);
    displayInventory();
    updateItemQuantity(1, 75);
    displayInventory();

    return 0;
}