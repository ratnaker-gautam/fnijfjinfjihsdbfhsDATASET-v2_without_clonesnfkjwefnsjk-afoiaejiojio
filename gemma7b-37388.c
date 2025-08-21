//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void displayItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void updateQuantity(char name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Item not found.\n");
}

int main() {
    Item item1 = {"Paracetamol", 10, 5.0};
    addItem(item1);

    Item item2 = {"Ibuprofen", 5, 6.5};
    addItem(item2);

    displayItems();

    updateQuantity("Paracetamol", 15);

    displayItems();

    return 0;
}