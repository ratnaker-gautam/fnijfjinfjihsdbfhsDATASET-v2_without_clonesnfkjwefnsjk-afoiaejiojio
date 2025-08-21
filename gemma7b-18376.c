//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: all-encompassing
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
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void showItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void updateItemQuantity(char name[], int newQuantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = newQuantity;
            break;
        }
    }
}

void updateItemPrice(char name[], float newPrice) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].price = newPrice;
            break;
        }
    }
}

void deleteItem(char name[]) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            break;
        }
    }
}

int main() {
    addItem("Paracetamol", 10, 5.0);
    addItem("Ibuprofen", 15, 6.0);
    addItem("Acetaminophen", 8, 4.5);
    showItems();

    updateItemQuantity("Paracetamol", 12);
    updateItemPrice("Ibuprofen", 6.5);
    deleteItem("Acetaminophen");
    showItems();

    return 0;
}