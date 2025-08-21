//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of products
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
    char name[50];
    int quantity;
    double price;
} Product;

// Define the global array of products
Product products[MAX_PRODUCTS];

// Define the number of products in the inventory
int num_products = 0;

// Define the function to add a product to the inventory
void add_product(char* name, int quantity, double price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory full!\n");
        return;
    }
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;
    num_products++;
}

// Define the function to display the inventory
void display_inventory() {
    printf("Inventory:\n");
    printf("--------------------\n");
    printf("Name\tQuantity\tPrice\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s\t%d\t%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

// Define the main function
int main() {
    char name[50];
    int quantity;
    double price;
    
    // Initialize the inventory
    num_products = 0;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(products[i].name, "");
        products[i].quantity = 0;
        products[i].price = 0.0;
    }
    
    // Add some products to the inventory
    add_product("Apple", 100, 0.50);
    add_product("Banana", 50, 0.25);
    add_product("Orange", 75, 0.75);
    
    // Display the inventory
    display_inventory();
    
    // Add more products to the inventory
    while (num_products < MAX_PRODUCTS) {
        printf("Enter the name of the product: ");
        scanf("%s", name);
        printf("Enter the quantity of the product: ");
        scanf("%d", &quantity);
        printf("Enter the price of the product: ");
        scanf("%lf", &price);
        add_product(name, quantity, price);
    }
    
    // Display the updated inventory
    display_inventory();
    
    return 0;
}