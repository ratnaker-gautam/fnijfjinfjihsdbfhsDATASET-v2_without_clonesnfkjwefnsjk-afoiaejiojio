//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void displayInventory() {
    printf("The Great Inventory of the Mighty Merchant:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d units, Price: %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void addToInventory(char name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot found, expand the inventory
    printf("Error: Inventory full!\n");
}

int main() {
    // Initialize the inventory
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].price = 0.0f;
    }

    // Add items to the inventory
    addToInventory("Sword", 10, 10.0f);
    addToInventory("Shield", 5, 8.0f);
    addToInventory("Potion", 20, 5.0f);

    // Display the inventory
    displayInventory();

    return 0;
}