//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: futuristic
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
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
        }
    }
}

double getItemPrice(char *name) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].price;
        }
    }
    return -1;
}

int main() {
    Item item1 = {"Medicate", 10, 20.0};
    addItem(item1);

    Item item2 = {"Tylenol", 20, 15.0};
    addItem(item2);

    updateItemQuantity("Medicate", 15);

    double price = getItemPrice("Tylenol");
    printf("Price of Tylenol: %f\n", price);

    return 0;
}