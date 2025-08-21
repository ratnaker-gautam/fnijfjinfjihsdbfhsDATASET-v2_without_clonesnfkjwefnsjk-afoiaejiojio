//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME_LENGTH 255
#define MAX_ITEM_PRICE 999.99

typedef struct Item {
    char name[MAX_ITEM_NAME_LENGTH];
    double price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

void initItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].price = 0.0;
        items[i].quantity = 0;
    }
}

void addItem(char *name, double price, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Inventory full.\n");
}

double getItemPrice(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].price;
        }
    }

    return -1.0;
}

int getItemQuantity(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].quantity;
        }
    }

    return -1;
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

int main() {
    initItems();

    addItem("Paracetamol", 2.50, 10);
    addItem("Ibuprofen", 3.00, 20);
    addItem("Tylenol", 2.25, 15);

    double price = getItemPrice("Paracetamol");
    printf("Price of Paracetamol: $%.2lf\n", price);

    int quantity = getItemQuantity("Ibuprofen");
    printf("Quantity of Ibuprofen: %d\n", quantity);

    updateItemQuantity("Tylenol", 25);
    quantity = getItemQuantity("Tylenol");
    printf("Updated quantity of Tylenol: %d\n", quantity);

    return 0;
}