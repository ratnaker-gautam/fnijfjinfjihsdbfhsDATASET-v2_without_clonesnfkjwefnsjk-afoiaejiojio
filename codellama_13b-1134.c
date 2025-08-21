//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: happy
// A unique C Product Inventory System example program in a happy style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure for a product
typedef struct {
    char name[50];
    int quantity;
    double price;
} Product;

// Function to print a product
void print_product(Product p) {
    printf("Product: %s\n", p.name);
    printf("Quantity: %d\n", p.quantity);
    printf("Price: %.2f\n", p.price);
}

// Function to add a product
void add_product(Product p, Product* products, int* num_products) {
    products[*num_products] = p;
    *num_products += 1;
}

// Function to remove a product
void remove_product(Product p, Product* products, int* num_products) {
    for (int i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, p.name) == 0) {
            products[i] = products[*num_products - 1];
            *num_products -= 1;
            break;
        }
    }
}

// Function to search for a product
int search_product(Product p, Product* products, int num_products) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, p.name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    // Initialize the product array
    Product products[100];
    int num_products = 0;

    // Add some products
    Product p1 = {"Apple", 5, 2.50};
    Product p2 = {"Banana", 10, 1.50};
    Product p3 = {"Orange", 3, 3.00};
    add_product(p1, products, &num_products);
    add_product(p2, products, &num_products);
    add_product(p3, products, &num_products);

    // Print the products
    for (int i = 0; i < num_products; i++) {
        print_product(products[i]);
    }

    // Remove a product
    Product p4 = {"Banana", 10, 1.50};
    remove_product(p4, products, &num_products);

    // Print the products again
    for (int i = 0; i < num_products; i++) {
        print_product(products[i]);
    }

    // Search for a product
    Product p5 = {"Orange", 3, 3.00};
    int index = search_product(p5, products, num_products);
    if (index >= 0) {
        printf("Product found at index %d\n", index);
    } else {
        printf("Product not found\n");
    }

    return 0;
}