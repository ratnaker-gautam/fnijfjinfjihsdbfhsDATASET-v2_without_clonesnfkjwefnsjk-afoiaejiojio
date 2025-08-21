//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX];

void initializeItems() {
    for (int i = 0; i < MAX; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].price = 0.0f;
    }
}

void addItem(char name, int quantity, float price) {
    for (int i = 0; i < MAX; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Item list is full.\n");
}

void updateItemQuantity(char name, int quantity) {
    for (int i = 0; i < MAX; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void printItems() {
    printf("Items:\n");
    for (int i = 0; i < MAX; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    initializeItems();

    addItem("Apple", 10, 1.20f);
    addItem("Banana", 5, 0.80f);
    addItem("Orange", 7, 1.00f);

    updateItemQuantity("Apple", 15);

    printItems();

    return 0;
}