//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store product information
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Function to add a product to the inventory
void add_product(product *inventory, int *count) {
    // Get the product details from the user
    printf("Enter product name: ");
    scanf("%s", inventory[*count].name);
    printf("Enter product quantity: ");
    scanf("%d", &inventory[*count].quantity);
    printf("Enter product price: ");
    scanf("%f", &inventory[*count].price);

    // Increment the product count
    *count = *count + 1;
}

// Function to search for a product in the inventory
int search_product(product *inventory, int count, char *name) {
    // Iterate over the inventory to find the product
    for (int i = 0; i < count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }

    // Product not found
    return -1;
}

// Function to update a product in the inventory
void update_product(product *inventory, int count) {
    // Get the product name from the user
    char name[50];
    printf("Enter product name: ");
    scanf("%s", name);

    // Search for the product in the inventory
    int index = search_product(inventory, count, name);

    // If the product is found, update its details
    if (index != -1) {
        printf("Enter new product quantity: ");
        scanf("%d", &inventory[index].quantity);
        printf("Enter new product price: ");
        scanf("%f", &inventory[index].price);
    } else {
        printf("Product not found!\n");
    }
}

// Function to delete a product from the inventory
void delete_product(product *inventory, int *count) {
    // Get the product name from the user
    char name[50];
    printf("Enter product name: ");
    scanf("%s", name);

    // Search for the product in the inventory
    int index = search_product(inventory, *count, name);

    // If the product is found, delete it from the inventory
    if (index != -1) {
        for (int i = index; i < *count - 1; i++) {
            inventory[i] = inventory[i + 1];
        }

        // Decrement the product count
        *count = *count - 1;
    } else {
        printf("Product not found!\n");
    }
}

// Function to display the inventory
void display_inventory(product *inventory, int count) {
    // Print the header
    printf("\nInventory:\n");
    printf("---------------------------------------------------------\n");
    printf("| Name | Quantity | Price | Total |\n");
    printf("---------------------------------------------------------\n");

    // Iterate over the inventory and print the product details
    for (int i = 0; i < count; i++) {
        printf("| %-20s | %-8d | %-6.2f | %-5.2f |\n", inventory[i].name, inventory[i].quantity, inventory[i].price, inventory[i].quantity * inventory[i].price);
    }

    // Print the footer
    printf("---------------------------------------------------------\n");
}

// Main function
int main() {
    // Initialize the product inventory
    product inventory[100];
    int count = 0;

    // Display the menu
    while (1) {
        printf("\nProduct Inventory System\n");
        printf("-------------------------\n");
        printf("1. Add a product\n");
        printf("2. Search for a product\n");
        printf("3. Update a product\n");
        printf("4. Delete a product\n");
        printf("5. Display the inventory\n");
        printf("6. Quit\n");
        printf("-------------------------\n");
        printf("Enter your choice: ");

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                add_product(inventory, &count);
                break;
            case 2:
                char name[50];
                printf("Enter product name: ");
                scanf("%s", name);

                int index = search_product(inventory, count, name);

                if (index != -1) {
                    printf("Product found!\n");
                    printf("Name: %s\n", inventory[index].name);
                    printf("Quantity: %d\n", inventory[index].quantity);
                    printf("Price: %.2f\n", inventory[index].price);
                } else {
                    printf("Product not found!\n");
                }
                break;
            case 3:
                update_product(inventory, count);
                break;
            case 4:
                delete_product(inventory, &count);
                break;
            case 5:
                display_inventory(inventory, count);
                break;
            case 6:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}