//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Item;

void addItem(Item *items, int numItems, char *name, int quantity, float price) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Cannot add more than %d items.\n", MAX_ITEMS);
        return;
    }
    strncpy(items[numItems].name, name, MAX_NAME_LENGTH);
    items[numItems].quantity = quantity;
    items[numItems].price = price;
    numItems++;
}

void displayItems(Item *items, int numItems) {
    printf("Items in stock:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s - %d in stock, $%.2f each\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void purchaseItem(Item *items, int numItems, char *name) {
    int found = 0;
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            if (items[i].quantity > 0) {
                printf("Purchased %s - %d left in stock.\n", name, items[i].quantity - 1);
                items[i].quantity--;
            } else {
                printf("Error: %s is out of stock.\n", name);
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Error: %s not found in stock.\n", name);
    }
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    // Add some items to the store
    addItem(items, numItems, "Band-Aids", 500, 0.05);
    addItem(items, numItems, "Aspirin", 200, 0.10);
    addItem(items, numItems, "Cough Syrup", 100, 2.50);

    // Display the initial inventory
    displayItems(items, numItems);

    // Simulate some purchases
    purchaseItem(items, numItems, "Band-Aids");
    purchaseItem(items, numItems, "Aspirin");
    purchaseItem(items, numItems, "Cough Syrup");
    purchaseItem(items, numItems, "Tylenol");

    // Display the updated inventory
    displayItems(items, numItems);

    return 0;
}