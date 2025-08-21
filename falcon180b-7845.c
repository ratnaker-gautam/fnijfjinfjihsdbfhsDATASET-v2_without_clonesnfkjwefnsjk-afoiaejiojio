//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 100
#define MAX_PRICE 100000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Item;

void addItem(Item *items, int count, char *name, int quantity, float price) {
    if (count >= MAX_ITEMS) {
        printf("Error: Cannot add more items. Maximum limit reached.\n");
        return;
    }

    strcpy(items[count].name, name);
    items[count].quantity = quantity;
    items[count].price = price;

    printf("Item added successfully.\n");
}

void updateItem(Item *items, int count, char *name, int quantity, float price) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            items[i].price = price;

            printf("Item updated successfully.\n");
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void deleteItem(Item *items, int count, char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            for (int j = i; j < count - 1; j++) {
                items[j] = items[j + 1];
            }

            count--;

            printf("Item deleted successfully.\n");
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void displayItems(Item *items, int count) {
    printf("Items:\n");

    for (int i = 0; i < count; i++) {
        printf("%s - Quantity: %d - Price: %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item items[MAX_ITEMS];
    int count = 0;

    addItem(items, count, "Aspirin", 100, 0.50);
    addItem(items, count, "Band-Aid", 50, 1.00);

    displayItems(items, count);

    updateItem(items, count, "Aspirin", 200, 0.75);

    displayItems(items, count);

    deleteItem(items, count, "Band-Aid");

    displayItems(items, count);

    return 0;
}