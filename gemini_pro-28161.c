//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store product details
typedef struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

// Function to initialize the product inventory system
void initializeInventory(Product* inventory, int size) {
    for (int i = 0; i < size; i++) {
        inventory[i].id = 0;
        strcpy(inventory[i].name, "");
        inventory[i].quantity = 0;
        inventory[i].price = 0.0f;
    }
}

// Function to add a new product to the inventory
void addProduct(Product* inventory, int size, Product newProduct) {
    int found = 0;
    for (int i = 0; i < size; i++) {
        if (inventory[i].id == 0) {
            inventory[i] = newProduct;
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Inventory is full! Cannot add new product.\n");
    }
}

// Function to search for a product in the inventory by ID
Product* findProductById(Product* inventory, int size, int id) {
    for (int i = 0; i < size; i++) {
        if (inventory[i].id == id) {
            return &inventory[i];
        }
    }
    return NULL;
}

// Function to search for a product in the inventory by name
Product* findProductByName(Product* inventory, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return &inventory[i];
        }
    }
    return NULL;
}

// Function to update the quantity of a product in the inventory
void updateProductQuantity(Product* inventory, int size, int id, int newQuantity) {
    Product* product = findProductById(inventory, size, id);
    if (product != NULL) {
        product->quantity = newQuantity;
    } else {
        printf("Product not found!\n");
    }
}

// Function to delete a product from the inventory
void deleteProduct(Product* inventory, int size, int id) {
    int found = 0;
    for (int i = 0; i < size; i++) {
        if (inventory[i].id == id) {
            inventory[i] = (Product){0, "", 0, 0.0f};
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Product not found!\n");
    }
}

// Function to print the inventory
void printInventory(Product* inventory, int size) {
    printf("Inventory:\n");
    for (int i = 0; i < size; i++) {
        if (inventory[i].id != 0) {
            printf("%d %s %d %.2f\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

int main() {
    // Initialize the inventory system
    const int inventorySize = 100;
    Product inventory[inventorySize];
    initializeInventory(inventory, inventorySize);

    // Add some products to the inventory
    Product product1 = {1, "Apple", 10, 1.0f};
    Product product2 = {2, "Orange", 20, 2.0f};
    Product product3 = {3, "Banana", 30, 3.0f};
    addProduct(inventory, inventorySize, product1);
    addProduct(inventory, inventorySize, product2);
    addProduct(inventory, inventorySize, product3);

    // Search for a product by ID
    Product* foundProduct = findProductById(inventory, inventorySize, 2);
    if (foundProduct != NULL) {
        printf("Product found: %d %s %d %.2f\n", foundProduct->id, foundProduct->name, foundProduct->quantity, foundProduct->price);
    } else {
        printf("Product not found!\n");
    }

    // Search for a product by name
    foundProduct = findProductByName(inventory, inventorySize, "Banana");
    if (foundProduct != NULL) {
        printf("Product found: %d %s %d %.2f\n", foundProduct->id, foundProduct->name, foundProduct->quantity, foundProduct->price);
    } else {
        printf("Product not found!\n");
    }

    // Update the quantity of a product
    updateProductQuantity(inventory, inventorySize, 1, 15);

    // Delete a product
    deleteProduct(inventory, inventorySize, 3);

    // Print the inventory
    printInventory(inventory, inventorySize);

    return 0;
}