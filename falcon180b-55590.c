//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    double price;
} Item;

void addItem(Item items[], int count, char name[], int quantity, double price) {
    if (count >= MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(items[count].name, name);
    items[count].quantity = quantity;
    items[count].price = price;

    printf("Item added: %s\n", items[count].name);
}

void removeItem(Item items[], int count, char name[]) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item removed: %s\n", items[i].name);
            memmove(&items[i], &items[i+1], sizeof(Item) * (count - i - 1));
            count--;
            break;
        }
    }
}

void updateItem(Item items[], int count, char name[], int quantity, double price) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            items[i].price = price;
            printf("Item updated: %s\n", items[i].name);
            break;
        }
    }
}

void displayInventory(Item items[], int count) {
    int i;

    printf("Inventory:\n");
    for (i = 0; i < count; i++) {
        printf("%s - Quantity: %d - Price: %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item inventory[MAX_ITEMS];
    int count = 0;

    addItem(inventory, count, "Apple", 100, 0.50);
    addItem(inventory, count, "Banana", 50, 0.25);
    addItem(inventory, count, "Cherry", 25, 0.75);

    displayInventory(inventory, count);

    removeItem(inventory, count, "Banana");

    displayInventory(inventory, count);

    updateItem(inventory, count, "Apple", 75, 0.60);

    displayInventory(inventory, count);

    return 0;
}