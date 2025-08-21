//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    char name[32];
    uint32_t quantity;
    float price;
} product_t;

int main() {
    product_t *inventory = NULL;
    int inventory_size = 0;

    // Add a new product to the inventory
    void add_product(char *name, uint32_t quantity, float price) {
        inventory = realloc(inventory, (inventory_size + 1) * sizeof(product_t));
        strcpy(inventory[inventory_size].name, name);
        inventory[inventory_size].quantity = quantity;
        inventory[inventory_size].price = price;
        inventory_size++;
    }

    // Remove a product from the inventory
    void remove_product(char *name) {
        int i;
        for (i = 0; i < inventory_size; i++) {
            if (strcmp(inventory[i].name, name) == 0) {
                break;
            }
        }
        if (i < inventory_size) {
            memmove(&inventory[i], &inventory[i + 1], (inventory_size - i - 1) * sizeof(product_t));
            inventory_size--;
        }
    }

    // Print the inventory
    void print_inventory() {
        int i;
        printf("Inventory:\n");
        for (i = 0; i < inventory_size; i++) {
            printf("  - %s: %u @ $%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }

    // Get the total value of the inventory
    float get_total_value() {
        float total = 0;
        int i;
        for (i = 0; i < inventory_size; i++) {
            total += inventory[i].quantity * inventory[i].price;
        }
        return total;
    }

    // Main program
    add_product("Apples", 10, 0.50);
    add_product("Oranges", 5, 0.75);
    add_product("Bananas", 15, 0.25);

    print_inventory();

    printf("Total value: $%.2f\n", get_total_value());

    remove_product("Oranges");

    print_inventory();

    printf("Total value: $%.2f\n", get_total_value());

    return 0;
}