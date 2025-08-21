//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int size;
} Inventory;

// Function to initialize the inventory
void initializeInventory(Inventory* inv) {
    inv->size = 0;
}

// Function to add an item to the inventory
void addItem(Inventory* inv, const char* name, float price, int quantity) {
    if (inv->size < MAX_ITEMS) {
        strcpy(inv->items[inv->size].name, name);
        inv->items[inv->size].price = price;
        inv->items[inv->size].quantity = quantity;
        inv->size++;
    } else {
        printf("Inventory is full! Cannot add new item.\n");
    }
}

// Function to sort the inventory by item name (alphabetical order)
void sortInventoryByName(Inventory* inv) {
    for (int i = 0; i < inv->size - 1; i++) {
        for (int j = i + 1; j < inv->size; j++) {
            if (strcmp(inv->items[i].name, inv->items[j].name) > 0) {
                Item temp = inv->items[i];
                inv->items[i] = inv->items[j];
                inv->items[j] = temp;
            }
        }
    }
}

// Function to display the inventory
void displayInventory(const Inventory* inv) {
    printf("Inventory:\n");
    printf("| %-20s | %-10s | %-8s |\n", "Item Name", "Price", "Quantity");
    printf("|----------------------|-----------|----------|\n");
    for (int i = 0; i < inv->size; i++) {
        printf("| %-20s | $%-9.2f | %-8d |\n", inv->items[i].name, inv->items[i].price, inv->items[i].quantity);
    }
    printf("|----------------------|-----------|----------|\n");
}

// Function to find an item by name
Item* findItemByName(Inventory* inv, const char* name) {
    for (int i = 0; i < inv->size; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            return &inv->items[i];
        }
    }
    return NULL;
}

// Function to generate a sales report
void generateSalesReport(const Inventory* inv) {
    float totalSales = 0.0;
    printf("Sales Report:\n");
    printf("| %-20s | %-10s | %-8s |\n", "Item Name", "Price", "Quantity Sold");
    printf("|----------------------|-----------|----------|\n");
    for (int i = 0; i < inv->size; i++) {
        float sales = inv->items[i].price * inv->items[i].quantity;
        printf("| %-20s | $%-9.2f | %-8d |\n", inv->items[i].name, inv->items[i].price, inv->items[i].quantity);
        totalSales += sales;
    }
    printf("|----------------------|-----------|----------|\n");
    printf("Total Sales: $%.2f\n", totalSales);
}

// Main function
int main() {
    Inventory inventory;
    initializeInventory(&inventory);

    addItem(&inventory, "Apple", 0.99, 50);
    addItem(&inventory, "Banana", 0.59, 100);
    addItem(&inventory, "Orange", 0.79, 75);
    addItem(&inventory, "Mango", 1.49, 30);
    addItem(&inventory, "Grapes", 2.99, 20);

    sortInventoryByName(&inventory);
    displayInventory(&inventory);

    // Finding an item
    char itemToFind[MAX_NAME_LEN];
    printf("Enter item name to find: ");
    scanf("%49s", itemToFind);
    Item* foundItem = findItemByName(&inventory, itemToFind);
    if (foundItem) {
        printf("Item found: %s, Price: $%.2f, Quantity: %d\n", foundItem->name, foundItem->price, foundItem->quantity);
    } else {
        printf("Item not found in inventory.\n");
    }

    // Generating sales report
    generateSalesReport(&inventory);

    return 0;
}