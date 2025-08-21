//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

// Struct to hold item data
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

// Function to add an item to inventory
void addItem(Item* inventory, int count, char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_ITEMS) {
            printf("Error: Inventory full.\n");
            exit(1);
        }

        strcpy(inventory[count].name, line);
        inventory[count].quantity = 0;
        inventory[count].price = 0.0;
        count++;
    }

    fclose(fp);
}

// Function to display inventory
void displayInventory(Item inventory[], int count) {
    printf("Inventory:\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\t$%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Function to update item quantity
void updateQuantity(Item inventory[], int count, char* name, int qty) {
    for (int i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity += qty;
            break;
        }
    }
}

// Function to calculate total inventory value
float calculateTotalValue(Item inventory[], int count) {
    float total = 0.0;
    for (int i = 0; i < count; i++) {
        total += (inventory[i].quantity * inventory[i].price);
    }
    return total;
}

int main() {
    Item inventory[MAX_ITEMS];
    int count = 0;

    // Add items from file
    addItem(inventory, count, "items.txt");

    // Display initial inventory
    displayInventory(inventory, count);

    // Update item quantities
    updateQuantity(inventory, count, "Apples", 10);
    updateQuantity(inventory, count, "Oranges", -5);

    // Display updated inventory
    displayInventory(inventory, count);

    // Calculate total inventory value
    float totalValue = calculateTotalValue(inventory, count);
    printf("Total inventory value: $%.2f\n", totalValue);

    return 0;
}