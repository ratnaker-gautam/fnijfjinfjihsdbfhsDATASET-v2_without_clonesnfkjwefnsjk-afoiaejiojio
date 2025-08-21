//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name[], int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Maximum number of items reached.\n");
}

void updateItemQuantity(char name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void getItemPrice(char name, double *price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            *price = items[i].price;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    addItem("Paracetamol", 20, 5.0);
    addItem("Ibuprofen", 15, 6.0);
    addItem("Tylenol", 10, 4.0);

    updateItemQuantity("Paracetamol", 25);

    double price;
    getItemPrice("Ibuprofen", &price);

    printf("Price of Ibuprofen: %.2lf\n", price);

    return 0;
}