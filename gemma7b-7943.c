//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_ITEMS 10

typedef struct Item {
    char name[20];
    double price;
    int quantity;
} Item;

Item items[MAX_NUM_ITEMS];

void initializeItems() {
    for (int i = 0; i < MAX_NUM_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].price = 0.0;
        items[i].quantity = 0;
    }
}

void addItem(char *name, double price, int quantity) {
    for (int i = 0; i < MAX_NUM_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Maximum number of items exceeded.\n");
}

void printItems() {
    for (int i = 0; i < MAX_NUM_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %.2lf, %d\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

int main() {
    initializeItems();
    addItem("Banana", 1.20, 5);
    addItem("Apple", 0.80, 3);
    addItem("Orange", 0.90, 2);
    printItems();

    return 0;
}