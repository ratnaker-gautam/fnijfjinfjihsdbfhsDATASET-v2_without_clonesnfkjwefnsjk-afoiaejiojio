//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

void addItem(Item items[], int size, char* name, int quantity, float price) {
    if (size >= MAX_SIZE) {
        printf("Warehouse is full. Cannot add more items.\n");
        return;
    }

    strcpy(items[size].name, name);
    items[size].quantity = quantity;
    items[size].price = price;

    printf("Item added successfully: %s\n", name);
}

void displayItems(Item items[], int size) {
    printf("Items in the warehouse:\n");
    for (int i = 0; i < size; i++) {
        printf("%s - Quantity: %d - Price: %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void searchItem(Item items[], int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item found: %s\n", name);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Price: %.2f\n", items[i].price);
            break;
        }
    }
}

void removeItem(Item items[], int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item removed: %s\n", name);
            return;
        }
    }

    printf("Item not found.\n");
}

int main() {
    Item warehouse[MAX_SIZE];
    int size = 0;

    addItem(warehouse, size, "Baker Street Irregulars", 10, 5.99);
    addItem(warehouse, size, "The Adventure of the Speckled Band", 5, 7.99);
    addItem(warehouse, size, "A Study in Scarlet", 20, 3.99);

    displayItems(warehouse, size);

    searchItem(warehouse, size, "Baker Street Irregulars");

    removeItem(warehouse, size, "The Adventure of the Speckled Band");

    displayItems(warehouse, size);

    return 0;
}