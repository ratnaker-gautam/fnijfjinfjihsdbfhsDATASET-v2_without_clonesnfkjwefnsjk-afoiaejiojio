//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define structure for products
typedef struct {
    char *name;
    int quantity;
    double price;
} Product;

// Function to add a new product to the inventory
void addProduct(Product *inventory, int size, char *name, int quantity, double price) {
    if (size == 0) {
        printf("Inventory is full.\n");
        return;
    }

    // Allocate memory for the new product
    Product *newProduct = (Product *)malloc(sizeof(Product));

    // Copy the product data to the new product
    newProduct->name = strdup(name);
    newProduct->quantity = quantity;
    newProduct->price = price;

    // Add the new product to the inventory
    inventory[size] = *newProduct;
    size++;
}

// Function to remove a product from the inventory
void removeProduct(Product *inventory, int size, char *name) {
    int i;

    // Search for the product in the inventory
    for (i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Free memory for the product
            free(inventory[i].name);

            // Remove the product from the inventory
            for (int j = i; j < size - 1; j++) {
                inventory[j] = inventory[j + 1];
            }

            size--;

            return;
        }
    }

    printf("Product not found.\n");
}

// Function to update the quantity of a product in the inventory
void updateQuantity(Product *inventory, int size, char *name, int quantity) {
    int i;

    // Search for the product in the inventory
    for (i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Update the quantity of the product
            inventory[i].quantity = quantity;

            return;
        }
    }

    printf("Product not found.\n");
}

// Function to display the inventory
void displayInventory(Product *inventory, int size) {
    printf("Inventory:\n");
    printf("Name\tQuantity\tPrice\n");

    for (int i = 0; i < size; i++) {
        printf("%s\t%d\t%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    Product inventory[100];
    int size = 0;

    // Add some products to the inventory
    addProduct(inventory, size, "Apple", 10, 0.50);
    addProduct(inventory, size, "Banana", 20, 0.25);
    addProduct(inventory, size, "Orange", 5, 0.75);

    // Display the initial inventory
    displayInventory(inventory, size);

    // Remove a product from the inventory
    removeProduct(inventory, size, "Banana");

    // Display the updated inventory
    displayInventory(inventory, size);

    // Update the quantity of a product in the inventory
    updateQuantity(inventory, size, "Apple", 15);

    // Display the updated inventory
    displayInventory(inventory, size);

    return 0;
}