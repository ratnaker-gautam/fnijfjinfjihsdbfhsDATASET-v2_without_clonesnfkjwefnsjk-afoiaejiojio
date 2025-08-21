//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define data structures
typedef struct {
    char name[50];
    int stock;
    float price;
} Item;

typedef struct {
    Item items[100];
    int top;
} Inventory;

// Function prototypes
void initInv(Inventory *inv);
void addItem(Inventory *inv, const char *name, int stock, float price);
void displayInv(const Inventory *inv);
void searchInv(const Inventory *inv, const char *name);

// Initialize inventory
void initInv(Inventory *inv) {
    inv->top = -1;
}

// Add item to inventory
void addItem(Inventory *inv, const char *name, int stock, float price) {
    if (inv->top >= 99) {
        printf("Inventory is full.\n");
        return;
    }
    strcpy(inv->items[++inv->top].name, name);
    inv->items[inv->top].stock = stock;
    inv->items[inv->top].price = price;
}

// Display inventory
void displayInv(const Inventory *inv) {
    if (inv->top < 0) {
        printf("Inventory is empty.\n");
        return;
    }
    printf("---------------------\n");
    printf("| Name              |\n");
    printf("|--------------------|\n");
    printf("| Stock             |\n");
    printf("|--------------------|\n");
    printf("| Price             |\n");
    printf("---------------------\n");
    for (int i = 0; i <= inv->top; i++) {
        printf("| %-15s | %-5d | %.2f |\n", inv->items[i].name, inv->items[i].stock, inv->items[i].price);
    }
}

// Search inventory for item
void searchInv(const Inventory *inv, const char *name) {
    int found = -1;
    for (int i = 0; i <= inv->top; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        printf("Item not found.\n");
    } else {
        printf("Item found:\n");
        printf("Name: %s\n", inv->items[found].name);
        printf("Stock: %d\n", inv->items[found].stock);
        printf("Price: %.2f\n", inv->items[found].price);
    }
}

// Main function
int main() {
    Inventory inv;
    initInv(&inv);

    addItem(&inv, "Apple", 10, 0.5);
    addItem(&inv, "Banana", 20, 0.3);
    addItem(&inv, "Orange", 15, 0.6);

    displayInv(&inv);

    searchInv(&inv, "Banana");

    return 0;
}