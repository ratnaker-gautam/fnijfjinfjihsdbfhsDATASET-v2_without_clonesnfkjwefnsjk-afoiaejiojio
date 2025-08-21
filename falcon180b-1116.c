//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
} Item;

void addItem(Item items[], int numItems, char* name, char* description, int quantity, float price) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[numItems].name, name);
    strcpy(items[numItems].description, description);
    items[numItems].quantity = quantity;
    items[numItems].price = price;

    numItems++;
}

void displayItems(Item items[], int numItems) {
    printf("Item Name\tItem Description\tQuantity\tPrice\n");

    for (int i = 0; i < numItems; i++) {
        printf("%-50s\t%-100s\t%d\t$%.2f\n", items[i].name, items[i].description, items[i].quantity, items[i].price);
    }
}

void searchItems(Item items[], int numItems, char* searchTerm) {
    int found = 0;

    for (int i = 0; i < numItems; i++) {
        if (strstr(items[i].name, searchTerm) || strstr(items[i].description, searchTerm)) {
            displayItem(items[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No items found.\n");
    }
}

void displayItem(Item item) {
    printf("Item Name: %s\n", item.name);
    printf("Item Description: %s\n", item.description);
    printf("Quantity: %d\n", item.quantity);
    printf("Price: $%.2f\n\n", item.price);
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Item 1", "This is item 1", 10, 5.99);
    addItem(items, numItems, "Item 2", "This is item 2", 20, 9.99);
    addItem(items, numItems, "Item 3", "This is item 3", 30, 7.99);

    displayItems(items, numItems);

    char searchTerm[MAX_NAME_LENGTH];
    printf("Enter a search term: ");
    scanf("%s", searchTerm);

    searchItems(items, numItems, searchTerm);

    return 0;
}