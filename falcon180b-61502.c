//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Item;

void addItem(Item items[], int numItems, char name[], int quantity) {
    int i;
    for (i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity += quantity;
            return;
        }
    }
    strcpy(items[numItems].name, name);
    items[numItems].quantity = quantity;
    numItems++;
}

void removeItem(Item items[], int numItems, char name[]) {
    int i;
    for (i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = 0;
            return;
        }
    }
}

void printInventory(Item items[], int numItems) {
    int i;
    for (i = 0; i < numItems; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d\n", items[i].name, items[i].quantity);
        }
    }
}

int main() {
    Item inventory[MAX_ITEMS];
    int numItems = 0;
    
    addItem(inventory, numItems, "Apples", 100);
    addItem(inventory, numItems, "Oranges", 50);
    addItem(inventory, numItems, "Bananas", 25);
    
    printf("Initial inventory:\n");
    printInventory(inventory, numItems);
    
    removeItem(inventory, numItems, "Apples");
    
    printf("\nAfter removing Apples:\n");
    printInventory(inventory, numItems);
    
    addItem(inventory, numItems, "Apples", 75);
    
    printf("\nAfter adding 75 Apples:\n");
    printInventory(inventory, numItems);
    
    return 0;
}