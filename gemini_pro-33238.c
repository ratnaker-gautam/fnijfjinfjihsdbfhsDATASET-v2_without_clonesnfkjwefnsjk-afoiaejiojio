//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Declare the array of products
product inventory[MAX_PRODUCTS];

// Declare the number of products in the inventory
int num_products = 0;

// Declare the main function
int main() {
    // Add some funny products to the inventory
    strcpy(inventory[0].name, "Giant Inflatable Chicken");
    inventory[0].quantity = 5;
    inventory[0].price = 19.99;

    strcpy(inventory[1].name, "Self-stirring Mug");
    inventory[1].quantity = 10;
    inventory[1].price = 9.99;

    strcpy(inventory[2].name, "Bacon Band-Aids");
    inventory[2].quantity = 15;
    inventory[2].price = 4.99;

    strcpy(inventory[3].name, "Llama Piñata");
    inventory[3].quantity = 20;
    inventory[3].price = 24.99;

    strcpy(inventory[4].name, "Unicorn Farts in a Jar");
    inventory[4].quantity = 25;
    inventory[4].price = 14.99;

    // Print the inventory
    printf("Welcome to the Funny Product Inventory System!\n");
    printf("We have %d products in stock:\n", num_products);
    for (int i = 0; i < num_products; i++) {
        printf("  - %s (%d in stock, $%.2f each)\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }

    // Get the user's input
    char input[50];
    printf("\nWhat would you like to do?\n");
    printf("  - Add a product (type \"add\")\n");
    printf("  - Remove a product (type \"remove\")\n");
    printf("  - Quit (type \"quit\")\n");
    scanf("%s", input);

    // Process the user's input
    if (strcmp(input, "add") == 0) {
        // Get the product's name, quantity, and price
        char name[50];
        int quantity;
        float price;
        printf("Enter the product's name: ");
        scanf("%s", name);
        printf("Enter the product's quantity: ");
        scanf("%d", &quantity);
        printf("Enter the product's price: ");
        scanf("%f", &price);

        // Add the product to the inventory
        strcpy(inventory[num_products].name, name);
        inventory[num_products].quantity = quantity;
        inventory[num_products].price = price;
        num_products++;

        // Print the updated inventory
        printf("\nProduct added!\n");
        printf("We now have %d products in stock:\n", num_products);
        for (int i = 0; i < num_products; i++) {
            printf("  - %s (%d in stock, $%.2f each)\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    } else if (strcmp(input, "remove") == 0) {
        // Get the product's name
        char name[50];
        printf("Enter the product's name: ");
        scanf("%s", name);

        // Find the product in the inventory
        int index = -1;
        for (int i = 0; i < num_products; i++) {
            if (strcmp(inventory[i].name, name) == 0) {
                index = i;
                break;
            }
        }

        // If the product was found, remove it from the inventory
        if (index != -1) {
            for (int i = index; i < num_products - 1; i++) {
                inventory[i] = inventory[i + 1];
            }
            num_products--;

            // Print the updated inventory
            printf("\nProduct removed!\n");
            printf("We now have %d products in stock:\n", num_products);
            for (int i = 0; i < num_products; i++) {
                printf("  - %s (%d in stock, $%.2f each)\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
            }
        } else {
            // If the product was not found, print an error message
            printf("\nProduct not found!\n");
        }
    } else if (strcmp(input, "quit") == 0) {
        // Quit the program
        printf("\nGoodbye!\n");
        return 0;
    } else {
        // Print an error message
        printf("\nInvalid input!\n");
    }

    // Return to the main loop
    return main();
}