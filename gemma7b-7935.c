//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void updateInventory(Item item) {
    int i = findItem(item.name);
    if (i == -1) {
        addItem(item);
    } else {
        items[i].quantity += item.quantity;
    }
}

int findItem(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, item.name);
            items[i].quantity = item.quantity;
            items[i].price = item.price;
            return;
        }
    }
    printf("Error: Inventory is full.\n");
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    Item item2 = {"Orange", 5, 1.40};
    Item item3 = {"Banana", 7, 1.30};

    updateInventory(item1);
    updateInventory(item2);
    updateInventory(item3);

    item1.quantity += 5;
    updateInventory(item1);

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }

    return 0;
}