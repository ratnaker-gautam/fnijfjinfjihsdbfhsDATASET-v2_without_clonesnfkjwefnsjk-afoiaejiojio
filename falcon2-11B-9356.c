//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a product
typedef struct {
    char name[50];
    float price;
    int quantity;
} Product;

// Function to add a new product to the inventory
void addProduct(Product* products, int size, char* name, float price, int quantity) {
    if (size == 0) {
        strcpy(products[0].name, name);
        products[0].price = price;
        products[0].quantity = quantity;
        return;
    }
    
    for (int i = 0; i < size; i++) {
        if (strcmp(name, products[i].name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }
    
    if (size < 100) {
        strcpy(products[size].name, name);
        products[size].price = price;
        products[size].quantity = quantity;
    }
    else {
        Product* newProduct = (Product*)malloc(sizeof(Product));
        if (newProduct == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        strcpy(newProduct->name, name);
        newProduct->price = price;
        newProduct->quantity = quantity;
        products[size].quantity += quantity;
        products[size + 1] = *newProduct;
    }
}

// Function to remove a product from the inventory
void removeProduct(Product* products, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(name, products[i].name) == 0) {
            for (int j = i + 1; j < size; j++) {
                strcpy(products[i].name, products[j].name);
                products[i].price = products[j].price;
                products[i].quantity = products[j].quantity;
                j++;
            }
            size--;
            return;
        }
    }
    printf("Product not found in inventory!\n");
}

// Function to update the price of a product in the inventory
void updatePrice(Product* products, int size, char* name, float newPrice) {
    for (int i = 0; i < size; i++) {
        if (strcmp(name, products[i].name) == 0) {
            products[i].price = newPrice;
            return;
        }
    }
    printf("Product not found in inventory!\n");
}

// Function to display the inventory
void displayInventory(Product* products, int size) {
    printf("Product Inventory:\n");
    for (int i = 0; i < size; i++) {
        printf("Name: %s\n", products[i].name);
        printf("Price: %.2f\n", products[i].price);
        printf("Quantity: %d\n", products[i].quantity);
        printf("\n");
    }
}

int main() {
    Product products[100];
    int size = 0;
    
    // Add products to the inventory
    addProduct(products, size, "Apple", 0.99, 100);
    addProduct(products, size, "Banana", 0.79, 50);
    addProduct(products, size, "Orange", 1.29, 200);
    
    // Display the inventory
    displayInventory(products, size);
    
    // Remove a product from the inventory
    removeProduct(products, size, "Orange");
    
    // Update the price of a product in the inventory
    updatePrice(products, size, "Banana", 0.99);
    
    // Display the updated inventory
    displayInventory(products, size);
    
    return 0;
}