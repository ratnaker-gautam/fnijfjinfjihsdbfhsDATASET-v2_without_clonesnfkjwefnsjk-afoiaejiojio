//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

// Struct to hold product information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
} Product;

// Function to add a new product to the inventory
void addProduct(Product* inventory, int numProducts, char* name, char* description, int quantity, float price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }
    strcpy(inventory[numProducts].name, name);
    strcpy(inventory[numProducts].description, description);
    inventory[numProducts].quantity = quantity;
    inventory[numProducts].price = price;
    numProducts++;
}

// Function to display all products in the inventory
void displayInventory(Product* inventory, int numProducts) {
    printf("Product Inventory:\n");
    printf("-------------------\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%d. %s - %s (%d in stock) - $%.2f\n", i+1, inventory[i].name, inventory[i].description, inventory[i].quantity, inventory[i].price);
    }
}

// Function to search for a product by name
int searchByName(Product* inventory, int numProducts, char* name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    // Initialize inventory with some products
    Product inventory[MAX_PRODUCTS];
    int numProducts = 0;
    addProduct(inventory, numProducts, "T-Shirt", "A comfortable cotton t-shirt", 50, 19.99);
    addProduct(inventory, numProducts, "Jeans", "Classic blue jeans", 30, 49.99);
    addProduct(inventory, numProducts, "Sneakers", "White sneakers with black stripes", 20, 79.99);

    // Display initial inventory
    printf("Initial Inventory:\n");
    displayInventory(inventory, numProducts);

    // Add a new product
    char newName[MAX_NAME_LENGTH];
    char newDescription[MAX_DESCRIPTION_LENGTH];
    int newQuantity;
    float newPrice;
    printf("Enter name of new product: ");
    scanf("%s", newName);
    printf("Enter description of new product: ");
    scanf("%s", newDescription);
    printf("Enter quantity of new product: ");
    scanf("%d", &newQuantity);
    printf("Enter price of new product: ");
    scanf("%f", &newPrice);
    addProduct(inventory, numProducts, newName, newDescription, newQuantity, newPrice);

    // Display updated inventory
    printf("\nUpdated Inventory:\n");
    displayInventory(inventory, numProducts);

    // Search for a product by name
    char searchName[MAX_NAME_LENGTH];
    printf("\nEnter name of product to search for: ");
    scanf("%s", searchName);
    int index = searchByName(inventory, numProducts, searchName);
    if (index!= -1) {
        printf("\nProduct found:\n");
        printf("%s - %s (%d in stock) - $%.2f\n", inventory[index].name, inventory[index].description, inventory[index].quantity, inventory[index].price);
    } else {
        printf("Product not found.\n");
    }

    return 0;
}