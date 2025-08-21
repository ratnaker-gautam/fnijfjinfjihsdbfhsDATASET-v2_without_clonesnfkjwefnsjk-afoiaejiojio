//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void updateItem(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    addItem(name, quantity, price);
}

void addItem(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Inventory is full.\n");
}

void displayItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    updateItem("Apple", 10, 1.20);
    updateItem("Banana", 5, 0.80);
    updateItem("Orange", 7, 0.90);
    displayItems();

    addItem("Peach", 3, 1.50);
    displayItems();

    return 0;
}