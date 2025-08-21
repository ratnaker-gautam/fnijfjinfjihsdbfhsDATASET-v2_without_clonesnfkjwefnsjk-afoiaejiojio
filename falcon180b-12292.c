//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

// Define structure for product
struct product {
    int id;
    char name[50];
    char description[100];
    float price;
    int quantity;
};

// Function to add a product to the inventory
void addProduct(struct product* inventory, int size, int* count, struct product product) {
    // Check if there is space in the inventory
    if(*count >= size) {
        printf("Inventory is full. Cannot add product.\n");
        return;
    }

    // Add the product to the inventory
    inventory[*count] = product;
    (*count)++;
}

// Function to display the inventory
void displayInventory(struct product* inventory, int count) {
    printf("ID\tName\tDescription\tPrice\tQuantity\n");
    for(int i=0; i<count; i++) {
        printf("%d\t%s\t%s\t%.2f\t%d\n", inventory[i].id, inventory[i].name, inventory[i].description, inventory[i].price, inventory[i].quantity);
    }
}

// Function to search for a product in the inventory
int searchProduct(struct product* inventory, int count, int id) {
    for(int i=0; i<count; i++) {
        if(inventory[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Function to update the quantity of a product in the inventory
void updateQuantity(struct product* inventory, int count, int id, int quantity) {
    int index = searchProduct(inventory, count, id);
    if(index!= -1) {
        inventory[index].quantity += quantity;
    }
}

int main() {
    struct product inventory[100];
    int count = 0;

    // Initialize the inventory with some products
    inventory[count++] = (struct product){1, "Apple", "Fresh and juicy", 0.50, 100};
    inventory[count++] = (struct product){2, "Banana", "Yellow and ripe", 0.25, 200};

    // Display the initial inventory
    displayInventory(inventory, count);

    // Add a new product to the inventory
    struct product newProduct = {3, "Orange", "Sweet and tangy", 0.75, 50};
    addProduct(inventory, 100, &count, newProduct);
    displayInventory(inventory, count);

    // Update the quantity of a product
    updateQuantity(inventory, count, 1, -25);
    displayInventory(inventory, count);

    return 0;
}