//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: energetic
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

void addItem(char *name, int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Item limit reached.\n");
}

void updateQuantity(char *name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

double calculateTotal(void) {
    double total = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        total += items[i].quantity * items[i].price;
    }
    return total;
}

void printInventory(void) {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d @ $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    addItem("Paracetamol", 200, 2.5);
    addItem("Ibuprofen", 150, 3.0);
    addItem("Acetaminophen", 100, 2.2);
    updateQuantity("Ibuprofen", 200);
    printInventory();
    double total = calculateTotal();
    printf("Total: $%.2f\n", total);

    return 0;
}