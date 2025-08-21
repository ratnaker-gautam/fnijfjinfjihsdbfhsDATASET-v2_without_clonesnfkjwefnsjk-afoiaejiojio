//GPT-4o-mini DATASET v1.0 Category: Product Inventory System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

Product inventory[MAX_PRODUCTS];
int productCount = 0;

void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        printf("Inventory full! Cannot add more products.\n");
        return;
    }
    
    Product newProduct;
    printf("Enter product ID: ");
    scanf("%d", &newProduct.id);
    printf("Enter product name: ");
    scanf(" %[^\n]", newProduct.name);
    printf("Enter quantity: ");
    scanf("%d", &newProduct.quantity);
    printf("Enter price: ");
    scanf("%f", &newProduct.price);

    inventory[productCount] = newProduct;
    productCount++;

    printf("Product added successfully!\n");
    displayProducts();
}

void displayProducts() {
    printf("\nCurrent Inventory:\n");
    printf("ID\tName\t\tQuantity\tPrice\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < productCount; i++) {
        printf("%d\t%-15s\t%d\t\t%.2f\n", 
            inventory[i].id, 
            inventory[i].name, 
            inventory[i].quantity, 
            inventory[i].price);
    }
    printf("-----------------------------------------\n");
}

void searchProduct(int id) {
    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == id) {
            printf("\nProduct found:\n");
            printf("ID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\n", 
                inventory[i].id, 
                inventory[i].name, 
                inventory[i].quantity, 
                inventory[i].price);
            return;
        }
    }
    printf("Product with ID %d not found.\n", id);
}

void searchProductPrompt() {
    int id;
    printf("Enter product ID to search: ");
    scanf("%d", &id);
    searchProduct(id);
}

void deleteProduct(int id) {
    int found = 0;
    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == id) {
            found = 1;
            for (int j = i; j < productCount - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            productCount--;
            printf("Product with ID %d deleted successfully!\n", id);
            break;
        }
    }
    if (!found) {
        printf("Product with ID %d not found.\n", id);
    }
    displayProducts();
}

void deleteProductPrompt() {
    int id;
    printf("Enter product ID to delete: ");
    scanf("%d", &id);
    deleteProduct(id);
}

void menu() {
    printf("\nProduct Inventory System\n");
    printf("1. Add Product\n");
    printf("2. Display Products\n");
    printf("3. Search Product\n");
    printf("4. Delete Product\n");
    printf("5. Exit\n");
    
    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            addProduct();
            menu();
            break;
        case 2:
            displayProducts();
            menu();
            break;
        case 3:
            searchProductPrompt();
            menu();
            break;
        case 4:
            deleteProductPrompt();
            menu();
            break;
        case 5:
            printf("Exiting program. Goodbye!\n");
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
            menu();
    }
}

int main() {
    printf("Welcome to the Product Inventory System!\n");
    menu();
    return 0;
}