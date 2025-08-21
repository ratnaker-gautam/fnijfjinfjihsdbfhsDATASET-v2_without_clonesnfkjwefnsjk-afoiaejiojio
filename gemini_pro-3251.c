//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products that can be stored in the warehouse
#define MAX_PRODUCTS 100

// Define the maximum length of a product name
#define MAX_PRODUCT_NAME_LENGTH 50

// Define the maximum number of characters in a product description
#define MAX_PRODUCT_DESCRIPTION_LENGTH 200

// Define the maximum number of characters in a product location
#define MAX_PRODUCT_LOCATION_LENGTH 50

// Define the maximum number of characters in a product category
#define MAX_PRODUCT_CATEGORY_LENGTH 50

// Define the maximum number of characters in a product supplier
#define MAX_PRODUCT_SUPPLIER_LENGTH 50

// Define the structure of a product
typedef struct product {
    char name[MAX_PRODUCT_NAME_LENGTH];
    char description[MAX_PRODUCT_DESCRIPTION_LENGTH];
    char location[MAX_PRODUCT_LOCATION_LENGTH];
    char category[MAX_PRODUCT_CATEGORY_LENGTH];
    char supplier[MAX_PRODUCT_SUPPLIER_LENGTH];
    int quantity;
    float price;
} product;

// Define the structure of the warehouse
typedef struct warehouse {
    product products[MAX_PRODUCTS];
    int num_products;
} warehouse;

// Create a new product
product create_product(char *name, char *description, char *location, char *category, char *supplier, int quantity, float price) {
    product product;
    strcpy(product.name, name);
    strcpy(product.description, description);
    strcpy(product.location, location);
    strcpy(product.category, category);
    strcpy(product.supplier, supplier);
    product.quantity = quantity;
    product.price = price;
    return product;
}

// Add a product to the warehouse
void add_product(warehouse *warehouse, product product) {
    if (warehouse->num_products < MAX_PRODUCTS) {
        warehouse->products[warehouse->num_products] = product;
        warehouse->num_products++;
    } else {
        printf("The warehouse is full. Cannot add more products.\n");
    }
}

// Remove a product from the warehouse
void remove_product(warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i] = warehouse->products[warehouse->num_products - 1];
            warehouse->num_products--;
            break;
        }
    }
}

// Find a product in the warehouse
product *find_product(warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            return &warehouse->products[i];
        }
    }
    return NULL;
}

// Print the products in the warehouse
void print_products(warehouse *warehouse) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%s\n", warehouse->products[i].name);
    }
}

// Get the total value of the products in the warehouse
float get_total_value(warehouse *warehouse) {
    int i;
    float total_value = 0;
    for (i = 0; i < warehouse->num_products; i++) {
        total_value += warehouse->products[i].quantity * warehouse->products[i].price;
    }
    return total_value;
}

// Main function
int main() {
    // Create a new warehouse
    warehouse warehouse;
    warehouse.num_products = 0;

    // Add some products to the warehouse
    add_product(&warehouse, create_product("Product 1", "This is product 1.", "Aisle 1", "Category 1", "Supplier 1", 10, 10.0));
    add_product(&warehouse, create_product("Product 2", "This is product 2.", "Aisle 2", "Category 2", "Supplier 2", 20, 20.0));
    add_product(&warehouse, create_product("Product 3", "This is product 3.", "Aisle 3", "Category 3", "Supplier 3", 30, 30.0));

    // Print the products in the warehouse
    printf("Products in the warehouse:\n");
    print_products(&warehouse);

    // Get the total value of the products in the warehouse
    float total_value = get_total_value(&warehouse);
    printf("Total value of the products in the warehouse: %.2f\n", total_value);

    return 0;
}