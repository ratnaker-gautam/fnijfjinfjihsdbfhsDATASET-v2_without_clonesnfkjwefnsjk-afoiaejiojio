//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: inquisitive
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

// Function to display the product details
void displayProduct(Product product) {
    printf("ID: %d\n", product.id);
    printf("Name: %s\n", product.name);
    printf("Quantity: %d\n", product.quantity);
    printf("Price: %.2f\n", product.price);
    printf("\n");
}

// Function to add a new product to the inventory
void addProduct(Product *inventory, int *count) {
    // Get the product details from the user
    printf("Enter the product ID: ");
    scanf("%d", &inventory[*count].id);
    printf("Enter the product name: ");
    scanf("%s", inventory[*count].name);
    printf("Enter the product quantity: ");
    scanf("%d", &inventory[*count].quantity);
    printf("Enter the product price: ");
    scanf("%f", &inventory[*count].price);

    // Increment the product count
    (*count)++;
}

// Function to search for a product in the inventory
Product searchProduct(Product *inventory, int count, int id) {
    // Iterate through the inventory to find the product with the given ID
    for (int i = 0; i < count; i++) {
        if (inventory[i].id == id) {
            // Return the product if found
            return inventory[i];
        }
    }

    // Return an empty product if not found
    Product emptyProduct;
    emptyProduct.id = -1;
    strcpy(emptyProduct.name, "");
    emptyProduct.quantity = 0;
    emptyProduct.price = 0.0;
    return emptyProduct;
}

// Function to update the quantity of a product in the inventory
void updateProduct(Product *inventory, int count, int id, int newQuantity) {
    // Iterate through the inventory to find the product with the given ID
    for (int i = 0; i < count; i++) {
        if (inventory[i].id == id) {
            // Update the quantity of the product
            inventory[i].quantity = newQuantity;
            break;
        }
    }
}

// Function to delete a product from the inventory
void deleteProduct(Product *inventory, int *count, int id) {
    // Iterate through the inventory to find the product with the given ID
    for (int i = 0; i < *count; i++) {
        if (inventory[i].id == id) {
            // Shift the remaining products down to fill the gap
            for (int j = i + 1; j < *count; j++) {
                inventory[j - 1] = inventory[j];
            }

            // Decrement the product count
            (*count)--;
            break;
        }
    }
}

// Main function
int main() {
    // Create an inventory of products
    Product inventory[100];

    // Initialize the product count
    int count = 0;

    // Display the options to the user
    int choice;
    do {
        printf("\nProduct Inventory System\n");
        printf("1. Add a new product\n");
        printf("2. Search for a product\n");
        printf("3. Update the quantity of a product\n");
        printf("4. Delete a product\n");
        printf("5. Display all products\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                addProduct(inventory, &count);
                break;
            case 2:
                // Get the product ID from the user
                int searchId;
                printf("Enter the product ID to search for: ");
                scanf("%d", &searchId);

                // Search for the product in the inventory
                Product product = searchProduct(inventory, count, searchId);

                // Display the product details if found
                if (product.id != -1) {
                    printf("Product found:\n");
                    displayProduct(product);
                } else {
                    printf("Product not found.\n");
                }
                break;
            case 3:
                // Get the product ID from the user
                int updateId;
                printf("Enter the product ID to update: ");
                scanf("%d", &updateId);

                // Get the new quantity from the user
                int newQuantity;
                printf("Enter the new quantity: ");
                scanf("%d", &newQuantity);

                // Update the quantity of the product in the inventory
                updateProduct(inventory, count, updateId, newQuantity);
                break;
            case 4:
                // Get the product ID from the user
                int deleteId;
                printf("Enter the product ID to delete: ");
                scanf("%d", &deleteId);

                // Delete the product from the inventory
                deleteProduct(inventory, &count, deleteId);
                break;
            case 5:
                // Display all the products in the inventory
                if (count == 0) {
                    printf("Inventory is empty.\n");
                } else {
                    printf("Products in the inventory:\n");
                    for (int i = 0; i < count; i++) {
                        displayProduct(inventory[i]);
                    }
                }
                break;
            case 6:
                // Exit the program
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 6.\n");
        }
    } while (choice != 6);

    return 0;
}