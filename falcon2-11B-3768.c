//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 10

int main() {
    // Initialize an array to hold the products
    char products[MAX_PRODUCTS][50];
    int num_products = 0;

    // Define a function to add a product to the store
    void addProduct(const char* name, const char* price) {
        strcpy(products[num_products++], name);
        strcpy(products[num_products++], price);
    }

    // Define a function to exit the program
    int exit() {
        printf("Exiting program...\n");
        return 0;
    }

    // Main menu loop
    int choice;
    while (1) {
        printf("\nMedical Store Management System\n");
        printf("1. Add Product\n");
        printf("2. View All Products\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Prompt the user for product name and price
                printf("Enter product name: ");
                char name[50];
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';

                printf("Enter product price: ");
                char price[50];
                fgets(price, sizeof(price), stdin);
                price[strcspn(price, "\n")] = '\0';

                // Call the addProduct function to add the product to the store
                addProduct(name, price);
                break;
            case 2:
                // Print all products in the store
                for (int i = 0; i < num_products; i++) {
                    printf("%s - %s\n", products[i], products[i + 1]);
                }
                break;
            case 3:
                // Call the exit function to exit the program
                exit();
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}