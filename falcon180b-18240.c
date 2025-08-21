//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct Item {
    char name[50];
    float price;
    int quantity;
};

void addItem(struct Item* items, int count, char name[], float price, int quantity) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[count].name, name);
    items[count].price = price;
    items[count].quantity = quantity;

    printf("Item added: %s - $%.2f - %d\n", items[count].name, items[count].price, items[count].quantity);
}

void removeItem(struct Item* items, int count, char name[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item removed: %s\n", name);
            count--;
            for (int j = i; j < count; j++) {
                items[j] = items[j + 1];
            }
            break;
        }
    }
}

void updateItem(struct Item* items, int count, char name[], float price, int quantity) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item updated: %s - $%.2f - %d\n", name, price, quantity);
            items[i].price = price;
            items[i].quantity = quantity;
            break;
        }
    }
}

void displayItems(struct Item* items, int count) {
    printf("\nItems:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

int main() {
    struct Item items[MAX_ITEMS];
    int count = 0;

    addItem(items, count, "Laptop", 1000.00, 1);
    addItem(items, count, "Phone", 500.00, 2);
    addItem(items, count, "Tablet", 300.00, 3);

    displayItems(items, count);

    removeItem(items, count, "Phone");

    displayItems(items, count);

    updateItem(items, count, "Laptop", 1200.00, 2);

    displayItems(items, count);

    return 0;
}