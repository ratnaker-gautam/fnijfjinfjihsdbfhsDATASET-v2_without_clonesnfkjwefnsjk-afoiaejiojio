//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: real-life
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

void addItem(char name, int quantity, float price) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}

    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void updateItemQuantity(char name, int quantity) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void getItemQuantity(char name) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Quantity: %d\n", items[i].quantity);
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    addItem("Apple", 10, 1.20);
    addItem("Banana", 8, 0.80);
    addItem("Orange", 12, 1.00);

    updateItemQuantity("Apple", 15);

    getItemQuantity("Apple");

    return 0;
}