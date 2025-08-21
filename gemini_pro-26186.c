//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

int main() {
    // Create an array of products
    Product products[] = {
        {"Apple", 10, 1.50},
        {"Banana", 15, 1.75},
        {"Orange", 20, 2.00},
        {"Grape", 12, 1.25},
        {"Strawberry", 8, 1.00}
    };

    // Get the number of products
    int num_products = sizeof(products) / sizeof(Product);

    // Display the products
    printf("Product Inventory System\n\n");
    printf("-------------------------\n");
    printf("| Name | Quantity | Price |\n");
    printf("-------------------------\n");
    for (int i = 0; i < num_products; i++) {
        printf("| %-15s | %-8d | %-6.2f |\n", products[i].name, products[i].quantity, products[i].price);
    }
    printf("-------------------------\n");

    // Get the user's input
    char choice;
    do {
        printf("\n\n");
        printf("1. Add a product\n");
        printf("2. Remove a product\n");
        printf("3. Update a product\n");
        printf("4. Search for a product\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);

        // Process the user's choice
        switch (choice) {
            case '1':
                // Add a product
                addProduct(products, &num_products);
                break;
            case '2':
                // Remove a product
                removeProduct(products, &num_products);
                break;
            case '3':
                // Update a product
                updateProduct(products, num_products);
                break;
            case '4':
                // Search for a product
                searchProduct(products, num_products);
                break;
            case '5':
                // Quit
                break;
            default:
                // Invalid choice
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    } while (choice != '5');

    return 0;
}

// Add a product to the inventory
void addProduct(Product products[], int *num_products) {
    // Get the product's name, quantity, and price
    char name[50];
    int quantity;
    float price;
    printf("Enter the product's name: ");
    scanf(" %s", name);
    printf("Enter the product's quantity: ");
    scanf(" %d", &quantity);
    printf("Enter the product's price: ");
    scanf(" %f", &price);

    // Create a new product
    Product product = {name, quantity, price};

    // Add the product to the array
    products[*num_products] = product;
    *num_products += 1;

    // Display the updated inventory
    printf("\nProduct added.\n");
    printf("-------------------------\n");
    printf("| Name | Quantity | Price |\n");
    printf("-------------------------\n");
    for (int i = 0; i < *num_products; i++) {
        printf("| %-15s | %-8d | %-6.2f |\n", products[i].name, products[i].quantity, products[i].price);
    }
    printf("-------------------------\n");
}

// Remove a product from the inventory
void removeProduct(Product products[], int *num_products) {
    // Get the product's name
    char name[50];
    printf("Enter the product's name: ");
    scanf(" %s", name);

    // Find the product's index
    int index = -1;
    for (int i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the product was found, remove it from the array
    if (index != -1) {
        for (int i = index; i < *num_products - 1; i++) {
            products[i] = products[i + 1];
        }
        *num_products -= 1;

        // Display the updated inventory
        printf("\nProduct removed.\n");
        printf("-------------------------\n");
        printf("| Name | Quantity | Price |\n");
        printf("-------------------------\n");
        for (int i = 0; i < *num_products; i++) {
            printf("| %-15s | %-8d | %-6.2f |\n", products[i].name, products[i].quantity, products[i].price);
        }
        printf("-------------------------\n");
    } else {
        // Product not found
        printf("Product not found.\n");
    }
}

// Update a product in the inventory
void updateProduct(Product products[], int num_products) {
    // Get the product's name
    char name[50];
    printf("Enter the product's name: ");
    scanf(" %s", name);

    // Find the product's index
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the product was found, update its quantity or price
    if (index != -1) {
        // Get the new quantity or price
        int choice;
        printf("1. Update quantity\n");
        printf("2. Update price\n");
        printf("Enter your choice: ");
        scanf(" %d", &choice);

        switch (choice) {
            case 1:
                // Update quantity
                int quantity;
                printf("Enter the new quantity: ");
                scanf(" %d", &quantity);
                products[index].quantity = quantity;
                break;
            case 2:
                // Update price
                float price;
                printf("Enter the new price: ");
                scanf(" %f", &price);
                products[index].price = price;
                break;
            default:
                // Invalid choice
                printf("Invalid choice. Please enter a number between 1 and 2.\n");
        }

        // Display the updated product
        printf("\nProduct updated.\n");
        printf("-------------------------\n");
        printf("| Name | Quantity | Price |\n");
        printf("-------------------------\n");
        printf("| %-15s | %-8d | %-6.2f |\n", products[index].name, products[index].quantity, products[index].price);
        printf("-------------------------\n");
    } else {
        // Product not found
        printf("Product not found.\n");
    }
}

// Search for a product in the inventory
void searchProduct(Product products[], int num_products) {
    // Get the product's name
    char name[50];
    printf("Enter the product's name: ");
    scanf(" %s", name);

    // Find the product's index
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the product was found, display its information
    if (index != -1) {
        printf("\nProduct found.\n");
        printf("-------------------------\n");
        printf("| Name | Quantity | Price |\n");
        printf("-------------------------\n");
        printf("| %-15s | %-8d | %-6.2f |\n", products[index].name, products[index].quantity, products[index].price);
        printf("-------------------------\n");
    } else {
        // Product not found
        printf("Product not found.\n");
    }
}