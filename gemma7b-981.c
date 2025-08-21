//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void displayInventory() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void addItem(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Inventory full.\n");
}

void removeItem(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = 0;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    addItem("Axolotl Extract", 10, 25.0);
    addItem("Unicorn Horn Powder", 5, 40.0);
    addItem("Dragon's Breath", 2, 10.0);
    displayInventory();

    removeItem("Unicorn Horn Powder");
    displayInventory();

    return 0;
}