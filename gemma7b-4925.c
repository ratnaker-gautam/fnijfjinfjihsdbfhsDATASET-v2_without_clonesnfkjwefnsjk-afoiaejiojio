//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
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

void getItemPrice(char *name, float *price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            *price = items[i].price;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    addItem("Paracetamol", 10, 2.5);
    addItem("Ibuprofen", 15, 3.0);
    addItem("Tylenol", 20, 2.7);

    updateItemQuantity("Ibuprofen", 20);

    float price;
    getItemPrice("Tylenol", &price);

    printf("The price of Tylenol is: %.2f\n", price);

    return 0;
}