//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: creative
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
void addProduct(Product* inventory, int index, char* name, int quantity, float price) {
    strcpy(inventory[index].name, name);
    inventory[index].quantity = quantity;
    inventory[index].price = price;
}

// Function to display the inventory
void displayInventory(Product* inventory, int numProducts) {
    printf("Product Inventory:\n");
    printf("-------------------\n");
    for(int i=0; i<numProducts; i++) {
        printf("Product %d:\n", i+1);
        printf("Name: %s\n", inventory[i].name);
        printf("Quantity: %d\n", inventory[i].quantity);
        printf("Price: $%.2f\n\n", inventory[i].price);
    }
}

// Function to search for a product by name
int searchProduct(Product* inventory, int numProducts, char* name) {
    for(int i=0; i<numProducts; i++) {
        if(strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to update the quantity of a product
void updateQuantity(Product* inventory, int index, int newQuantity) {
    inventory[index].quantity = newQuantity;
}

// Function to calculate the total value of the inventory
float calculateTotalValue(Product* inventory, int numProducts) {
    float totalValue = 0.0;
    for(int i=0; i<numProducts; i++) {
        totalValue += inventory[i].quantity * inventory[i].price;
    }
    return totalValue;
}

int main() {
    // Initialize inventory with some products
    Product inventory[MAX_PRODUCTS];
    int numProducts = 0;
    addProduct(inventory, numProducts++, "Apple", 100, 0.50);
    addProduct(inventory, numProducts++, "Banana", 50, 0.25);
    addProduct(inventory, numProducts++, "Cherry", 25, 0.75);

    // Display the initial inventory
    printf("Initial Inventory:\n");
    displayInventory(inventory, numProducts);

    // Search for a product and update its quantity
    int productIndex = searchProduct(inventory, numProducts, "Apple");
    if(productIndex!= -1) {
        updateQuantity(inventory, productIndex, 75);
        printf("Updated inventory:\n");
        displayInventory(inventory, numProducts);
    }

    // Calculate the total value of the inventory
    float totalValue = calculateTotalValue(inventory, numProducts);
    printf("Total value of inventory: $%.2f\n", totalValue);

    return 0;
}