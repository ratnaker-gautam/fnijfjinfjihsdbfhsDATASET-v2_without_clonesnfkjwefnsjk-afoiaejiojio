//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name[], int quantity, float price) {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {}
    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void showItems() {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void updateItemQuantity(char name, int quantity) {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
        }
    }
}

void updateItemPrice(char name, float price) {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].price = price;
        }
    }
}

int main() {
    addItem("Paracetamol", 10, 2.0);
    addItem("Ibuprofen", 15, 2.5);
    addItem("Acetaminophen", 20, 3.0);

    showItems();

    updateItemQuantity("Paracetamol", 12);
    updateItemPrice("Ibuprofen", 2.75);

    showItems();

    return 0;
}