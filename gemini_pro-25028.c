//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int quantity;
    float price;
} Product;

typedef struct {
    Product *products;
    int num_products;
} Inventory;

Inventory *create_inventory(int initial_size) {
    Inventory *inventory = malloc(sizeof(Inventory));
    inventory->products = malloc(sizeof(Product) * initial_size);
    inventory->num_products = 0;
    return inventory;
}

void destroy_inventory(Inventory *inventory) {
    for (int i = 0; i < inventory->num_products; i++) {
        free(inventory->products[i].name);
    }
    free(inventory->products);
    free(inventory);
}

void add_product(Inventory *inventory, Product product) {
    if (inventory->num_products == 0) {
        inventory->products = malloc(sizeof(Product));
    } else {
        inventory->products = realloc(inventory->products, sizeof(Product) * (inventory->num_products + 1));
    }
    inventory->products[inventory->num_products++] = product;
}

void remove_product(Inventory *inventory, int index) {
    if (index < 0 || index >= inventory->num_products) {
        return;
    }
    for (int i = index; i < inventory->num_products - 1; i++) {
        inventory->products[i] = inventory->products[i + 1];
    }
    inventory->num_products--;
    inventory->products = realloc(inventory->products, sizeof(Product) * inventory->num_products);
}

Product *find_product(Inventory *inventory, char *name) {
    for (int i = 0; i < inventory->num_products; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            return &inventory->products[i];
        }
    }
    return NULL;
}

void print_inventory(Inventory *inventory) {
    printf("Inventory:\n");
    for (int i = 0; i < inventory->num_products; i++) {
        printf("%s\t%d\t%.2f\n", inventory->products[i].name, inventory->products[i].quantity, inventory->products[i].price);
    }
}

int main() {
    Inventory *inventory = create_inventory(10);

    Product product1 = {"Apple", 10, 1.0};
    add_product(inventory, product1);

    Product product2 = {"Orange", 5, 1.5};
    add_product(inventory, product2);

    Product product3 = {"Banana", 15, 2.0};
    add_product(inventory, product3);

    // Print the inventory
    print_inventory(inventory);

    // Find a product
    Product *product = find_product(inventory, "Apple");
    if (product != NULL) {
        printf("Found product: %s\t%d\t%.2f\n", product->name, product->quantity, product->price);
    } else {
        printf("Product not found\n");
    }

    // Remove a product
    remove_product(inventory, 1);

    // Print the inventory
    print_inventory(inventory);

    // Destroy the inventory
    destroy_inventory(inventory);

    return 0;
}