//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

// Define a structure to represent a product
struct Product {
    char name[50];
    int quantity;
};

// Function to add a product to the inventory
void addProduct(struct Product* products, int* productCount, char* name, int quantity) {
    struct Product newProduct;
    strcpy(newProduct.name, name);
    newProduct.quantity = quantity;

    // Check if there is space in the inventory
    if (*productCount >= 100) {
        printf("Inventory is full, cannot add more products.\n");
        return;
    }

    // Add the new product to the inventory
    products[*productCount] = newProduct;
    (*productCount)++;
}

// Function to remove a product from the inventory
void removeProduct(struct Product* products, int* productCount, char* name) {
    int i;

    // Check if the product exists in the inventory
    for (i = 0; i < *productCount; i++) {
        if (strcmp(products[i].name, name) == 0) {
            break;
        }
    }

    // If the product does not exist, return
    if (i == *productCount) {
        printf("Product '%s' does not exist in the inventory.\n", name);
        return;
    }

    // Remove the product from the inventory
    for (i = *productCount - 1; i >= i; i--) {
        if (strcmp(products[i].name, name) == 0) {
            break;
        }
    }

    // Move the last product to the removed position
    struct Product temp = products[i];
    products[i] = products[(*productCount) - 1];
    products[(*productCount) - 1] = temp;

    // Decrease the product count
    (*productCount)--;
}

// Function to update the quantity of a product
void updateProduct(struct Product* products, int* productCount, char* name, int quantity) {
    int i;

    // Check if the product exists in the inventory
    for (i = 0; i < *productCount; i++) {
        if (strcmp(products[i].name, name) == 0) {
            break;
        }
    }

    // If the product does not exist, return
    if (i == *productCount) {
        printf("Product '%s' does not exist in the inventory.\n", name);
        return;
    }

    // Update the quantity of the product
    products[i].quantity = quantity;
}

// Function to display the inventory
void displayInventory(struct Product* products, int productCount) {
    int i;
    for (i = 0; i < productCount; i++) {
        printf("Product: %s, Quantity: %d\n", products[i].name, products[i].quantity);
    }
}

// Main function
int main() {
    struct Product products[100];
    int productCount = 0;

    // Add some products to the inventory
    addProduct(products, &productCount, "Chair", 10);
    addProduct(products, &productCount, "Table", 5);
    addProduct(products, &productCount, "Sofa", 3);

    // Display the inventory
    displayInventory(products, productCount);

    // Remove a product from the inventory
    removeProduct(products, &productCount, "Chair");

    // Display the updated inventory
    displayInventory(products, productCount);

    // Update the quantity of a product
    updateProduct(products, &productCount, "Table", 6);

    // Display the updated inventory
    displayInventory(products, productCount);

    return 0;
}