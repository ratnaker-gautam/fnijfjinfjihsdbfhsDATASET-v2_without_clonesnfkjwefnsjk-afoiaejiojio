//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: expert-level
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

void addItem(char name[], int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Item limit exceeded.\n");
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

double calculateTotalCost(char name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].price * items[i].quantity;
        }
    }
    printf("Error: Item not found.\n");
    return 0;
}

void displayItems() {
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d - %.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    addItem("Panadol", 20, 2.5);
    addItem("Paracetamol", 10, 2.2);
    addItem("Ibuprofen", 15, 2.7);

    updateItemQuantity("Panadol", 25);

    double totalCost = calculateTotalCost("Paracetamol");

    displayItems();

    printf("Total cost of Paracetamol: %.2lf\n", totalCost);

    return 0;
}