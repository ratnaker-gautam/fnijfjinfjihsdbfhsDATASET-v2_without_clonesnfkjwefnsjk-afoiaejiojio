//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
typedef struct product {
    int id;
    char *name;
    int quantity;
    float price;
} product;

// Warehouse structure
typedef struct warehouse {
    int num_products;
    product *products;
} warehouse;

// Create a new product
product *create_product(int id, char *name, int quantity, float price) {
    product *p = malloc(sizeof(product));
    if (p == NULL) {
        return NULL;
    }
    p->id = id;
    p->name = strdup(name);
    p->quantity = quantity;
    p->price = price;
    return p;
}

// Create a new warehouse
warehouse *create_warehouse() {
    warehouse *w = malloc(sizeof(warehouse));
    if (w == NULL) {
        return NULL;
    }
    w->num_products = 0;
    w->products = NULL;
    return w;
}

// Add a product to the warehouse
int add_product(warehouse *w, product *p) {
    if (w == NULL || p == NULL) {
        return -1;
    }
    w->products = realloc(w->products, (w->num_products + 1) * sizeof(product));
    if (w->products == NULL) {
        return -1;
    }
    w->products[w->num_products++] = *p;
    return 0;
}

// Remove a product from the warehouse
int remove_product(warehouse *w, int id) {
    if (w == NULL) {
        return -1;
    }
    for (int i = 0; i < w->num_products; i++) {
        if (w->products[i].id == id) {
            for (int j = i + 1; j < w->num_products; j++) {
                w->products[j - 1] = w->products[j];
            }
            w->num_products--;
            return 0;
        }
    }
    return -1;
}

// Print the warehouse inventory
void print_inventory(warehouse *w) {
    if (w == NULL) {
        return;
    }
    printf("Warehouse Inventory:\n");
    for (int i = 0; i < w->num_products; i++) {
        printf("Product %d: %s, Quantity: %d, Price: %.2f\n",
            w->products[i].id, w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
}

// Free the memory allocated for the warehouse
void free_warehouse(warehouse *w) {
    if (w == NULL) {
        return;
    }
    for (int i = 0; i < w->num_products; i++) {
        free(w->products[i].name);
    }
    free(w->products);
    free(w);
}

// Main function
int main() {
    // Create a new warehouse
    warehouse *w = create_warehouse();

    // Add some products to the warehouse
    product *p1 = create_product(1, "Apple", 10, 1.00);
    add_product(w, p1);
    product *p2 = create_product(2, "Orange", 5, 1.50);
    add_product(w, p2);
    product *p3 = create_product(3, "Banana", 15, 2.00);
    add_product(w, p3);

    // Print the warehouse inventory
    print_inventory(w);

    // Remove a product from the warehouse
    remove_product(w, 2);

    // Print the warehouse inventory again
    print_inventory(w);

    // Free the memory allocated for the warehouse
    free_warehouse(w);

    return 0;
}