//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: statistical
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
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void updateQuantity(char* name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Item not found.\n");
}

void removeItem(char* name) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            return;
        }
    }
    printf("Item not found.\n");
}

void listItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    addItem("Pain relievers", 10, 2.50);
    addItem("Acetaminophen", 20, 3.00);
    addItem("Ibuprofen", 15, 2.75);
    addItem("Tylenol", 12, 2.25);

    updateQuantity("Acetaminophen", 25);

    removeItem("Tylenol");

    listItems();

    return 0;
}