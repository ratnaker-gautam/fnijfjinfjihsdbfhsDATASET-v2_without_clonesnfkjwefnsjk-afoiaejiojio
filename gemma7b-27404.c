//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX];

void addItem(char name, int quantity, float price) {
    for (int i = 0; i < MAX; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Inventory is full.\n");
}

void updateQuantity(char name, int newQuantity) {
    for (int i = 0; i < MAX; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = newQuantity;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

void deleteItem(char name) {
    for (int i = 0; i < MAX; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            items[i].quantity = 0;
            items[i].price = 0.0;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

void displayItems() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d @ $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    addItem("Apple", 10, 1.20);
    addItem("Banana", 20, 1.30);
    addItem("Orange", 15, 1.40);

    updateQuantity("Apple", 12);

    deleteItem("Orange");

    displayItems();

    return 0;
}