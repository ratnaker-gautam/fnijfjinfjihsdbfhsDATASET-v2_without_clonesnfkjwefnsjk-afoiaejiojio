//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

struct Product {
    int id;
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
};

struct ProductInventory {
    struct Product products[MAX_PRODUCTS];
    int num_products;
};

void add_product(struct ProductInventory *inventory, struct Product *product) {
    if (inventory->num_products < MAX_PRODUCTS) {
        inventory->products[inventory->num_products] = *product;
        inventory->num_products++;
    } else {
        printf("Error: Inventory is full.\n");
    }
}

void remove_product(struct ProductInventory *inventory, int id) {
    for (int i = 0; i < inventory->num_products; i++) {
        if (inventory->products[i].id == id) {
            inventory->products[i] = inventory->products[inventory->num_products - 1];
            inventory->num_products--;
            return;
        }
    }
    printf("Error: Product with ID %d not found.\n", id);
}

void update_product(struct ProductInventory *inventory, struct Product *product) {
    for (int i = 0; i < inventory->num_products; i++) {
        if (inventory->products[i].id == product->id) {
            inventory->products[i] = *product;
            return;
        }
    }
    printf("Error: Product with ID %d not found.\n", product->id);
}

void print_product(struct Product *product) {
    printf("ID: %d\n", product->id);
    printf("Name: %s\n", product->name);
    printf("Description: %s\n", product->description);
    printf("Quantity: %d\n", product->quantity);
    printf("Price: %f\n", product->price);
    printf("\n");
}

void print_inventory(struct ProductInventory *inventory) {
    for (int i = 0; i < inventory->num_products; i++) {
        print_product(&inventory->products[i]);
    }
}

int main() {
    srand(time(NULL));

    struct ProductInventory inventory;
    inventory.num_products = 0;

    // Add some random products to the inventory
    for (int i = 0; i < 10; i++) {
        struct Product product;
        product.id = rand() % 1000;
        sprintf(product.name, "Product %d", product.id);
        sprintf(product.description, "This is product %d.", product.id);
        product.quantity = rand() % 100;
        product.price = (float)(rand() % 100) / 10.0;
        add_product(&inventory, &product);
    }

    // Print the inventory
    printf("Initial inventory:\n");
    print_inventory(&inventory);

    // Remove a product from the inventory
    remove_product(&inventory, 5);

    // Update a product in the inventory
    struct Product product;
    product.id = 3;
    strcpy(product.name, "Updated Product");
    strcpy(product.description, "This is an updated product.");
    product.quantity = 50;
    product.price = 10.0;
    update_product(&inventory, &product);

    // Print the inventory again
    printf("Updated inventory:\n");
    print_inventory(&inventory);

    return 0;
}