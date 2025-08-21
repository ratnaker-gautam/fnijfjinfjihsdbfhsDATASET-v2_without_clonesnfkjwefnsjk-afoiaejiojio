//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }

    printf("Error: Inventory is full.\n");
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

double getItemPrice(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].price;
        }
    }

    printf("Error: Item not found.\n");
    return -1;
}

void printItems() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    Item item1 = {"Tylenol", 20, 5.0};
    addItem(item1);

    Item item2 = {"Ibuprofen", 10, 4.0};
    addItem(item2);

    updateItemQuantity("Tylenol", 25);

    double price = getItemPrice("Ibuprofen");
    printf("Price of Ibuprofen: $%.2lf\n", price);

    printItems();

    return 0;
}