//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name, int quantity, double price) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

int findItem(char name) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void updateItemQuantity(char name, int quantity) {
    int itemIndex = findItem(name);
    if (itemIndex != -1) {
        items[itemIndex].quantity = quantity;
    }
}

double calculateTotalCost(char name) {
    int itemIndex = findItem(name);
    if (itemIndex != -1) {
        return items[itemIndex].price * items[itemIndex].quantity;
    }
    return 0.0;
}

int main() {
    addItem("Paracetamol", 10, 2.0);
    addItem("Ibuprofen", 5, 3.0);
    addItem("Acetaminophen", 7, 2.5);

    updateItemQuantity("Paracetamol", 15);

    double totalCost = calculateTotalCost("Acetaminophen");

    printf("Total cost of Acetaminophen: %.2lf", totalCost);

    return 0;
}