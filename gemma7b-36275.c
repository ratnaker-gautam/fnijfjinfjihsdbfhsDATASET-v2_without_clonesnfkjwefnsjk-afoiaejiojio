//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: secure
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

void addItem(char name[], int quantity, float price) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void updateItemQuantity(char name, int newQuantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = newQuantity;
            break;
        }
    }
}

void removeItem(char name) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            break;
        }
    }
}

void displayItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    addItem("Aspirin", 10, 2.50);
    addItem("Tylenol", 15, 2.25);
    addItem("Ibuprofen", 8, 2.75);

    displayItems();

    updateItemQuantity("Tylenol", 20);

    displayItems();

    removeItem("Ibuprofen");

    displayItems();

    return 0;
}