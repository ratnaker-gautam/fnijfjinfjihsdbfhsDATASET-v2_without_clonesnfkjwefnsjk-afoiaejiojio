//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: imaginative
// C Warehouse Management System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Declare the structs
typedef struct {
    char name[20];
    char location[20];
    char type[20];
    int quantity;
} Product;

typedef struct {
    char name[20];
    char location[20];
    char type[20];
    int quantity;
} Inventory;

typedef struct {
    char name[20];
    char location[20];
    char type[20];
    int quantity;
} Order;

// Declare the functions
void printProducts(Product products[], int numProducts);
void printInventory(Inventory inventory[], int numInventory);
void printOrders(Order orders[], int numOrders);
void updateInventory(Inventory inventory[], Product products[], int numProducts);
void updateOrders(Order orders[], Inventory inventory[], int numInventory);

// Main function
int main() {
    // Initialize the products
    Product products[5] = {
        {"Apple", "Shelf 1", "Fresh", 10},
        {"Orange", "Shelf 2", "Fresh", 20},
        {"Banana", "Shelf 3", "Fresh", 30},
        {"Cherry", "Shelf 4", "Fresh", 40},
        {"Pear", "Shelf 5", "Fresh", 50}
    };

    // Initialize the inventory
    Inventory inventory[5] = {
        {"Apple", "Shelf 1", "Fresh", 10},
        {"Orange", "Shelf 2", "Fresh", 20},
        {"Banana", "Shelf 3", "Fresh", 30},
        {"Cherry", "Shelf 4", "Fresh", 40},
        {"Pear", "Shelf 5", "Fresh", 50}
    };

    // Initialize the orders
    Order orders[5] = {
        {"Apple", "Shelf 1", "Fresh", 5},
        {"Orange", "Shelf 2", "Fresh", 10},
        {"Banana", "Shelf 3", "Fresh", 15},
        {"Cherry", "Shelf 4", "Fresh", 20},
        {"Pear", "Shelf 5", "Fresh", 25}
    };

    // Print the products
    printProducts(products, 5);

    // Print the inventory
    printInventory(inventory, 5);

    // Print the orders
    printOrders(orders, 5);

    // Update the inventory
    updateInventory(inventory, products, 5);

    // Update the orders
    updateOrders(orders, inventory, 5);

    // Print the updated inventory
    printInventory(inventory, 5);

    // Print the updated orders
    printOrders(orders, 5);

    return 0;
}

// Function to print the products
void printProducts(Product products[], int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        printf("Product %d: %s, %s, %s, %d\n", i + 1, products[i].name, products[i].location, products[i].type, products[i].quantity);
    }
}

// Function to print the inventory
void printInventory(Inventory inventory[], int numInventory) {
    for (int i = 0; i < numInventory; i++) {
        printf("Inventory %d: %s, %s, %s, %d\n", i + 1, inventory[i].name, inventory[i].location, inventory[i].type, inventory[i].quantity);
    }
}

// Function to print the orders
void printOrders(Order orders[], int numOrders) {
    for (int i = 0; i < numOrders; i++) {
        printf("Order %d: %s, %s, %s, %d\n", i + 1, orders[i].name, orders[i].location, orders[i].type, orders[i].quantity);
    }
}

// Function to update the inventory
void updateInventory(Inventory inventory[], Product products[], int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        for (int j = 0; j < numProducts; j++) {
            if (strcmp(products[i].name, inventory[j].name) == 0 && strcmp(products[i].location, inventory[j].location) == 0 && strcmp(products[i].type, inventory[j].type) == 0) {
                inventory[j].quantity += products[i].quantity;
                break;
            }
        }
    }
}

// Function to update the orders
void updateOrders(Order orders[], Inventory inventory[], int numInventory) {
    for (int i = 0; i < numInventory; i++) {
        for (int j = 0; j < numInventory; j++) {
            if (strcmp(orders[i].name, inventory[j].name) == 0 && strcmp(orders[i].location, inventory[j].location) == 0 && strcmp(orders[i].type, inventory[j].type) == 0) {
                inventory[j].quantity -= orders[i].quantity;
                break;
            }
        }
    }
}