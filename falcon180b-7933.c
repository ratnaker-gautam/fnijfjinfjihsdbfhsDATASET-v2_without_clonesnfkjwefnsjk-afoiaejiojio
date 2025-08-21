//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_PRICE 1000.00

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    float price;
    int quantity;
} Item;

void addItem(Item* items, int count, char* name, char* description, float price, int quantity) {
    if (count >= MAX_ITEMS) {
        printf("Error: Max items reached.\n");
        return;
    }

    strncpy(items[count].name, name, MAX_NAME_LEN);
    strncpy(items[count].description, description, MAX_DESCRIPTION_LEN);
    items[count].price = price;
    items[count].quantity = quantity;

    printf("Item added successfully.\n");
}

void viewItems(Item* items, int count) {
    printf("Item List:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Name: %s\n", i+1, items[i].name);
        printf("  Description: %s\n", items[i].description);
        printf("  Price: $%.2f\n", items[i].price);
        printf("  Quantity: %d\n\n", items[i].quantity);
    }
}

void updateItem(Item* items, int count, int index, char* name, char* description, float price, int quantity) {
    if (index >= count) {
        printf("Error: Invalid item index.\n");
        return;
    }

    strncpy(items[index].name, name, MAX_NAME_LEN);
    strncpy(items[index].description, description, MAX_DESCRIPTION_LEN);
    items[index].price = price;
    items[index].quantity = quantity;

    printf("Item updated successfully.\n");
}

void deleteItem(Item* items, int count, int index) {
    if (index >= count) {
        printf("Error: Invalid item index.\n");
        return;
    }

    for (int i = index; i < count-1; i++) {
        items[i] = items[i+1];
    }

    count--;

    printf("Item deleted successfully.\n");
}

int main() {
    Item items[MAX_ITEMS];
    int count = 0;

    addItem(items, count, "Item 1", "This is item 1", 10.00, 5);
    addItem(items, count, "Item 2", "This is item 2", 20.00, 3);

    viewItems(items, count);

    updateItem(items, count, 0, "Updated Item 1", "This is updated item 1", 15.00, 4);

    viewItems(items, count);

    deleteItem(items, count, 1);

    viewItems(items, count);

    return 0;
}