//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: artistic
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void displayItems() {
    printf("----------------------------------------\n");
    printf("   Item Name   | Quantity | Price |\n");
    printf("----------------------------------------\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%-20s | %d | %.2f |\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
    printf("----------------------------------------\n");
}

void addItem() {
    Item newItem;
    printf("Enter item name: ");
    scanf("%s", newItem.name);
    printf("Enter quantity: ");
    scanf("%d", &newItem.quantity);
    printf("Enter price: ");
    scanf("%f", &newItem.price);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            strcpy(items[i].name, newItem.name);
            items[i].quantity = newItem.quantity;
            items[i].price = newItem.price;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void updateItem() {
    Item itemToUpdate;
    printf("Enter item name: ");
    scanf("%s", itemToUpdate.name);
    printf("Enter new quantity: ");
    scanf("%d", &itemToUpdate.quantity);
    printf("Enter new price: ");
    scanf("%f", &itemToUpdate.price);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, itemToUpdate.name) == 0) {
            items[i].quantity = itemToUpdate.quantity;
            items[i].price = itemToUpdate.price;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void removeItem() {
    Item itemToRemove;
    printf("Enter item name: ");
    scanf("%s", itemToRemove.name);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, itemToRemove.name) == 0) {
            items[i].quantity = 0;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    displayItems();
    addItem();
    displayItems();
    updateItem();
    displayItems();
    removeItem();
    displayItems();

    return 0;
}