//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} Item;

void addItem(Item items[], int numItems, char name[], float price, int quantity) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity += quantity;
            return;
        }
    }
    items[numItems].name[0] = '\0';
    strcpy(items[numItems].name, name);
    items[numItems].price = price;
    items[numItems].quantity = quantity;
    numItems++;
}

void removeItem(Item items[], int numItems, char name[]) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = 0;
            return;
        }
    }
}

void updateItem(Item items[], int numItems, char name[], float price, int quantity) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }
}

void printItems(Item items[], int numItems) {
    for (int i = 0; i < numItems; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Aspirin", 5.99, 50);
    addItem(items, numItems, "Ibuprofen", 6.99, 30);
    addItem(items, numItems, "Tylenol", 7.99, 20);

    printItems(items, numItems);

    removeItem(items, numItems, "Aspirin");

    printItems(items, numItems);

    updateItem(items, numItems, "Ibuprofen", 7.49, 40);

    printItems(items, numItems);

    return 0;
}