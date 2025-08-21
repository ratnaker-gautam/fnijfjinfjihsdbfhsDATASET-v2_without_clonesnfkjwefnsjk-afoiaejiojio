//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char price[MAX_PRICE_LENGTH];
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Inventory;

void add_product(Inventory* inventory, const char* name, const char* price) {
    if (inventory->num_products < MAX_PRODUCTS) {
        strcpy(inventory->products[inventory->num_products].name, name);
        strcpy(inventory->products[inventory->num_products].price, price);
        inventory->num_products++;
    } else {
        printf("Inventory is full!\n");
    }
}

void remove_product(Inventory* inventory, const char* name) {
    int i;
    for (i = 0; i < inventory->num_products; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            for (int j = i; j < inventory->num_products - 1; j++) {
                inventory->products[j] = inventory->products[j + 1];
            }
            inventory->num_products--;
            break;
        }
    }
}

void update_product(Inventory* inventory, int index, const char* name, const char* price) {
    if (index < 0 || index >= inventory->num_products) {
        printf("Invalid index!\n");
    } else {
        strcpy(inventory->products[index].name, name);
        strcpy(inventory->products[index].price, price);
    }
}

void print_inventory(Inventory* inventory) {
    int i;
    printf("Inventory:\n");
    for (i = 0; i < inventory->num_products; i++) {
        printf("Product %d: %s, %s\n", i + 1, inventory->products[i].name, inventory->products[i].price);
    }
}

int main() {
    Inventory inventory;
    inventory.num_products = 0;
    
    add_product(&inventory, "Cyberpunk 2077", "59.99");
    add_product(&inventory, "The Witcher 3: Wild Hunt", "29.99");
    add_product(&inventory, "Assassin's Creed Valhalla", "59.99");
    add_product(&inventory, "Red Dead Redemption 2", "59.99");
    
    print_inventory(&inventory);
    
    remove_product(&inventory, "The Witcher 3: Wild Hunt");
    
    print_inventory(&inventory);
    
    update_product(&inventory, 1, "The Witcher 3: Wild Hunt", "39.99");
    
    print_inventory(&inventory);
    
    return 0;
}