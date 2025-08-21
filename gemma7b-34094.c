//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_ITEM_NUM 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEM_NUM];

void displayInventory() {
    int i;
    printf("Welcome to the Royal Apothecary!\n");
    printf("Here is your inventory:\n");
    for (i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d units @ %.2f each\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
    printf("\n");
}

void addToInventory(char *name, int quantity, float price) {
    int i;
    for (i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot found, expand inventory
    printf("Error: Inventory full!\n");
}

void updateQuantity(char *name, int quantity) {
    int i;
    for (i = 0; i < MAX_ITEM_NUM; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    // Item not found
    printf("Error: Item not found!\n");
}

void sellItem(char *name, int quantity) {
    int i;
    for (i = 0; i < MAX_ITEM_NUM; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity -= quantity;
            return;
        }
    }

    // Item not found
    printf("Error: Item not found!\n");
}

int main() {
    addToInventory("Healing Potion", 10, 5.0);
    addToInventory("Bandages", 20, 3.0);
    addToInventory("Potions", 5, 8.0);
    displayInventory();

    updateQuantity("Healing Potion", 15);
    sellItem("Bandages", 12);
    displayInventory();

    return 0;
}