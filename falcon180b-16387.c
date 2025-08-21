//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char id[10];
    char name[30];
    int quantity;
    float price;
} Item;

typedef struct {
    int top;
    Item inventory[MAX_SIZE];
} Inventory;

void initInventory(Inventory* inv) {
    inv->top = -1;
}

int isEmpty(Inventory* inv) {
    return inv->top == -1;
}

int isFull(Inventory* inv) {
    return inv->top == MAX_SIZE - 1;
}

void addItem(Inventory* inv, Item item) {
    if (isFull(inv)) {
        printf("Inventory is full.\n");
        return;
    }

    inv->inventory[++inv->top] = item;
}

void removeItem(Inventory* inv, char* id) {
    int i;

    for (i = 0; i <= inv->top; i++) {
        if (strcmp(inv->inventory[i].id, id) == 0) {
            inv->top--;

            if (i!= inv->top) {
                inv->inventory[i] = inv->inventory[inv->top];
            }

            break;
        }
    }
}

void displayInventory(Inventory* inv) {
    int i;

    if (isEmpty(inv)) {
        printf("Inventory is empty.\n");
        return;
    }

    for (i = 0; i <= inv->top; i++) {
        printf("ID: %s\n", inv->inventory[i].id);
        printf("Name: %s\n", inv->inventory[i].name);
        printf("Quantity: %d\n", inv->inventory[i].quantity);
        printf("Price: $%.2f\n\n", inv->inventory[i].price);
    }
}

int main() {
    Inventory inventory;
    initInventory(&inventory);

    addItem(&inventory, (Item) {"123", "Apple", 10, 1.00});
    addItem(&inventory, (Item) {"456", "Banana", 5, 0.50});
    addItem(&inventory, (Item) {"789", "Cherry", 3, 2.00});

    displayInventory(&inventory);

    removeItem(&inventory, "456");

    displayInventory(&inventory);

    return 0;
}