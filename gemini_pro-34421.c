//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Inventory array
product inventory[100];

// Initialize the inventory
void init_inventory() {
    for (int i = 0; i < 100; i++) {
        strcpy(inventory[i].name, "");
        inventory[i].quantity = 0;
        inventory[i].price = 0.0;
    }
}

// Add a product to the inventory
void add_product() {
    char name[50];
    int quantity;
    float price;

    printf("Enter product name: ");
    scanf("%s", name);

    printf("Enter product quantity: ");
    scanf("%d", &quantity);

    printf("Enter product price: ");
    scanf("%f", &price);

    // Find an empty slot in the inventory
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, "") == 0) {
            break;
        }
    }

    // If no empty slot is found, the inventory is full
    if (i == 100) {
        printf("Inventory is full!\n");
        return;
    }

    // Add the product to the inventory
    strcpy(inventory[i].name, name);
    inventory[i].quantity = quantity;
    inventory[i].price = price;

    printf("Product added successfully!\n");
}

// Remove a product from the inventory
void remove_product() {
    char name[50];

    printf("Enter product name: ");
    scanf("%s", name);

    // Find the product in the inventory
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product is not found, it does not exist in the inventory
    if (i == 100) {
        printf("Product not found!\n");
        return;
    }

    // Remove the product from the inventory
    strcpy(inventory[i].name, "");
    inventory[i].quantity = 0;
    inventory[i].price = 0.0;

    printf("Product removed successfully!\n");
}

// Update a product in the inventory
void update_product() {
    char name[50];
    int quantity;
    float price;

    printf("Enter product name: ");
    scanf("%s", name);

    // Find the product in the inventory
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product is not found, it does not exist in the inventory
    if (i == 100) {
        printf("Product not found!\n");
        return;
    }

    // Update the product
    printf("Enter new product quantity: ");
    scanf("%d", &quantity);

    printf("Enter new product price: ");
    scanf("%f", &price);

    inventory[i].quantity = quantity;
    inventory[i].price = price;

    printf("Product updated successfully!\n");
}

// Search for a product in the inventory
void search_product() {
    char name[50];

    printf("Enter product name: ");
    scanf("%s", name);

    // Find the product in the inventory
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product is not found, it does not exist in the inventory
    if (i == 100) {
        printf("Product not found!\n");
        return;
    }

    // Display the product details
    printf("Product name: %s\n", inventory[i].name);
    printf("Product quantity: %d\n", inventory[i].quantity);
    printf("Product price: %.2f\n", inventory[i].price);
}

// Display the inventory
void display_inventory() {
    printf("Inventory:\n");

    for (int i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, "") != 0) {
            printf("%s %d %.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

// Main function
int main() {
    // Initialize the inventory
    init_inventory();

    // Display the menu
    int choice;
    do {
        printf("1. Add a product\n");
        printf("2. Remove a product\n");
        printf("3. Update a product\n");
        printf("4. Search for a product\n");
        printf("5. Display the inventory\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_product();
                break;
            case 2:
                remove_product();
                break;
            case 3:
                update_product();
                break;
            case 4:
                search_product();
                break;
            case 5:
                display_inventory();
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 6);

    return 0;
}