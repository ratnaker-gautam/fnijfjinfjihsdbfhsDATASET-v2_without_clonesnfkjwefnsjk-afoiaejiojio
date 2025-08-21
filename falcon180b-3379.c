//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
typedef struct {
    char name[50];
    int quantity;
    double price;
} PRODUCT;

// Define the product inventory structure
typedef struct {
    PRODUCT products[100];
    int num_products;
} INVENTORY;

// Function to add a product to the inventory
void addProduct(INVENTORY* inventory, PRODUCT product) {
    inventory->products[inventory->num_products] = product;
    inventory->num_products++;
}

// Function to remove a product from the inventory
void removeProduct(INVENTORY* inventory, char productName[50]) {
    int i;
    for (i = 0; i < inventory->num_products; i++) {
        if (strcmp(inventory->products[i].name, productName) == 0) {
            inventory->num_products--;
            break;
        }
    }
}

// Function to update the quantity of a product in the inventory
void updateProductQuantity(INVENTORY* inventory, char productName[50], int newQuantity) {
    int i;
    for (i = 0; i < inventory->num_products; i++) {
        if (strcmp(inventory->products[i].name, productName) == 0) {
            inventory->products[i].quantity = newQuantity;
            break;
        }
    }
}

// Function to display the inventory
void displayInventory(INVENTORY* inventory) {
    int i;
    for (i = 0; i < inventory->num_products; i++) {
        printf("Product Name: %s\nQuantity: %d\nPrice: $%.2f\n", inventory->products[i].name, inventory->products[i].quantity, inventory->products[i].price);
    }
}

// Main function
int main() {
    INVENTORY inventory;
    inventory.num_products = 0;

    // Add some products to the inventory
    PRODUCT product1 = {"Apple", 10, 0.99};
    PRODUCT product2 = {"Banana", 5, 1.49};
    PRODUCT product3 = {"Cherry", 20, 2.99};
    addProduct(&inventory, product1);
    addProduct(&inventory, product2);
    addProduct(&inventory, product3);

    // Display the inventory
    printf("Initial Inventory:\n");
    displayInventory(&inventory);

    // Update the quantity of a product
    updateProductQuantity(&inventory, "Banana", 10);

    // Display the updated inventory
    printf("\nUpdated Inventory:\n");
    displayInventory(&inventory);

    // Remove a product from the inventory
    removeProduct(&inventory, "Cherry");

    // Display the updated inventory
    printf("\nFinal Inventory:\n");
    displayInventory(&inventory);

    return 0;
}