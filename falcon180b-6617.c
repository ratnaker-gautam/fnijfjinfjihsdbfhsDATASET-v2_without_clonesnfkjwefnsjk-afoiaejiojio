//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be stored in the warehouse
#define MAX_ITEMS 100

// Define the structure of an item in the warehouse
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

// Initialize the warehouse with empty items
Item warehouse[MAX_ITEMS] = {{""}};

// Function to add an item to the warehouse
void addItem(char* name, int quantity, float price) {
    // Find the first empty slot in the warehouse
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (warehouse[i].name[0] == '\0') {
            break;
        }
    }

    // Add the item to the warehouse
    strcpy(warehouse[i].name, name);
    warehouse[i].quantity = quantity;
    warehouse[i].price = price;

    printf("Item added: %s\n", name);
}

// Function to remove an item from the warehouse
void removeItem(char* name) {
    // Find the item in the warehouse
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            break;
        }
    }

    // Remove the item from the warehouse
    warehouse[i].name[0] = '\0';
    warehouse[i].quantity = 0;
    warehouse[i].price = 0;

    printf("Item removed: %s\n", name);
}

// Function to display the contents of the warehouse
void displayWarehouse() {
    printf("Warehouse Contents:\n");
    printf("--------------------\n");

    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (warehouse[i].name[0]!= '\0') {
            printf("%-20s %10d $%.2f\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
        }
    }
}

int main() {
    addItem("Swords", 50, 10.00);
    addItem("Shields", 30, 15.00);
    addItem("Armor", 20, 20.00);

    displayWarehouse();

    removeItem("Swords");

    displayWarehouse();

    return 0;
}