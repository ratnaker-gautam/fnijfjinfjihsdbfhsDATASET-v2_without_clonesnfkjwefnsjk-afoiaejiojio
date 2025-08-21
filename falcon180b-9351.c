//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a product in the inventory
typedef struct {
    char name[50];
    int quantity;
    double price;
} Product;

// Define the structure of the inventory
typedef struct {
    int size;
    int capacity;
    Product products[100];
} Inventory;

// Initialize the inventory with a given capacity
void initInventory(Inventory* inventory, int capacity) {
    inventory->size = 0;
    inventory->capacity = capacity;
}

// Add a product to the inventory
void addProduct(Inventory* inventory, Product product) {
    if (inventory->size >= inventory->capacity) {
        printf("Inventory is full. Cannot add product.\n");
        return;
    }
    inventory->products[inventory->size] = product;
    inventory->size++;
}

// Remove a product from the inventory
void removeProduct(Inventory* inventory, char* name) {
    int i;
    for (i = 0; i < inventory->size; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            inventory->size--;
            memmove(&inventory->products[i], &inventory->products[i+1], (inventory->size - i) * sizeof(Product));
            break;
        }
    }
}

// Display the current state of the inventory
void displayInventory(Inventory* inventory) {
    printf("Inventory:\n");
    printf("Size: %d, Capacity: %d\n", inventory->size, inventory->capacity);
    printf("Products:\n");
    int i;
    for (i = 0; i < inventory->size; i++) {
        printf("Name: %s, Quantity: %d, Price: $%.2f\n", inventory->products[i].name, inventory->products[i].quantity, inventory->products[i].price);
    }
}

// Main function to test the inventory system
int main() {
    Inventory inventory;
    initInventory(&inventory, 10);
    addProduct(&inventory, (Product){.name="Apple",.quantity=5,.price=1.00});
    addProduct(&inventory, (Product){.name="Banana",.quantity=3,.price=0.50});
    displayInventory(&inventory);
    removeProduct(&inventory, "Banana");
    displayInventory(&inventory);
    return 0;
}