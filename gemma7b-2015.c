//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, item.name);
            items[i].quantity = item.quantity;
            items[i].price = item.price;
            return;
        }
    }
    printf("Error: Item list is full.\n");
}

void showItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void updateItemQuantity(char *name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

void deleteItem(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            items[i].quantity = 0;
            items[i].price = 0.0f;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

int main() {
    Item item1 = {"Tylenol", 20, 5.0f};
    addItem(item1);

    Item item2 = {"Ibuprofen", 10, 4.0f};
    addItem(item2);

    showItems();

    updateItemQuantity("Tylenol", 25);

    showItems();

    deleteItem("Ibuprofen");

    showItems();

    return 0;
}