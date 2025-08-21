//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: authentic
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

void addItem(char* name, int quantity, float price) {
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

void updateItemQuantity(char* name, int newQuantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = newQuantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void calculateTotalCost(float* totalCost) {
    *totalCost = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        *totalCost += items[i].quantity * items[i].price;
    }
}

void printInventory() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    addItem("Acetaminophen", 100, 1.25);
    addItem("Ibuprofen", 50, 1.50);
    addItem("Tylenol", 75, 1.75);

    updateItemQuantity("Acetaminophen", 120);

    float totalCost;
    calculateTotalCost(&totalCost);

    printf("Total cost: $%.2f\n", totalCost);

    printInventory();

    return 0;
}