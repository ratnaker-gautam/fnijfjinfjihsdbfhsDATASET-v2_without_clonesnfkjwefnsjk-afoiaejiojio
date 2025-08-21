//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

// Product structure
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Function to add a product to the inventory
void addProduct(Product inventory[], int n, char name[], int quantity, float price) {
    if (n == MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }
    strcpy(inventory[n].name, name);
    inventory[n].quantity = quantity;
    inventory[n].price = price;
    n++;
}

// Function to display the inventory
void displayInventory(Product inventory[], int n) {
    printf("Product Inventory:\n");
    for (int i = 0; i < n; i++) {
        printf("%s\t%d\t$%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Function to search for a product in the inventory
int searchProduct(Product inventory[], int n, char name[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to update the quantity of a product in the inventory
void updateQuantity(Product inventory[], int n, char name[], int quantity) {
    int index = searchProduct(inventory, n, name);
    if (index == -1) {
        printf("Product not found.\n");
        return;
    }
    inventory[index].quantity += quantity;
}

// Function to calculate the total value of the inventory
float calculateTotalValue(Product inventory[], int n) {
    float totalValue = 0.0;
    for (int i = 0; i < n; i++) {
        totalValue += inventory[i].quantity * inventory[i].price;
    }
    return totalValue;
}

int main() {
    Product inventory[MAX_PRODUCTS];
    int n = 0;

    // Example usage
    addProduct(inventory, n, "Apple", 10, 1.00);
    addProduct(inventory, n, "Banana", 5, 0.50);
    addProduct(inventory, n, "Cherry", 2, 2.00);

    displayInventory(inventory, n);

    updateQuantity(inventory, n, "Apple", 5);

    displayInventory(inventory, n);

    printf("Total value of inventory: $%.2f\n", calculateTotalValue(inventory, n));

    return 0;
}