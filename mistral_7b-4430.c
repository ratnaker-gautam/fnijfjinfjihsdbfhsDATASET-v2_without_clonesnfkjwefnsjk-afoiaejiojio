//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int stock;
    float price;
} InventoryItem;

InventoryItem inventory[MAX_ITEMS];
int numItems = 0;

void addItem(char *name, int quantity, float price) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(inventory[numItems].name, name);
    inventory[numItems].stock = quantity;
    inventory[numItems].price = price;

    numItems++;
}

void removeItem(char *name) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].stock = 0;
            numItems--;
            for (int j = i; j < numItems; j++) {
                strcpy(inventory[j].name, inventory[j+1].name);
            }
            break;
        }
    }
}

void checkStock(char *name, int *stock) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            *stock = inventory[i].stock;
            break;
        }
    }
}

void displayInventory() {
    printf("\nCurrent Inventory:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s: %d units, $%.2f per unit\n", inventory[i].name, inventory[i].stock, inventory[i].price);
    }
}

int main() {
    addItem("Apples", 50, 0.5);
    addItem("Bananas", 30, 0.75);
    addItem("Oranges", 40, 0.6);

    int appleStock;
    checkStock("Apples", &appleStock);
    printf("There are %d apples in inventory.\n", appleStock);

    removeItem("Bananas");

    displayInventory();

    return 0;
}