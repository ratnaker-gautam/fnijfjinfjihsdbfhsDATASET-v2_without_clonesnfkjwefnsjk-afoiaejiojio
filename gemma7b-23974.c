//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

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

void updateItemQuantity(char name, int newQuantity) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = newQuantity;
            break;
        }
    }
}

double calculateTotalCost(char name) {
    int i = 0;
    double totalCost = 0.0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            totalCost += items[i].quantity * items[i].price;
        }
    }
    return totalCost;
}

int main() {
    addItem("Paracetamol", 10, 2.0);
    addItem("Ibuprofen", 5, 3.5);
    addItem("Acetaminophen", 7, 1.5);

    updateItemQuantity("Paracetamol", 15);

    double totalCost = calculateTotalCost("Paracetamol");

    printf("Total cost of Paracetamol: %.2lf", totalCost);

    return 0;
}