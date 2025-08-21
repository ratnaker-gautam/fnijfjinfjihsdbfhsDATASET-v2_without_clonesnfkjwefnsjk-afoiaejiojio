//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

Product inventory[] = {
    {"Apple", 100, 0.50},
    {"Banana", 50, 0.75},
    {"Orange", 25, 1.00},
    {"Grape", 10, 1.50},
    {"Strawberry", 5, 2.00}
};

int main() {
    printf("Welcome to the Acme Product Inventory System!\n");
    printf("Where we have everything you need, except for a sense of humor.\n\n");

    int choice;
    do {
        printf("1. Add a product\n");
        printf("2. Remove a product\n");
        printf("3. Update a product\n");
        printf("4. Display all products\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                removeProduct();
                break;
            case 3:
                updateProduct();
                break;
            case 4:
                displayProducts();
                break;
            case 5:
                printf("Thanks for using the Acme Product Inventory System!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

void addProduct() {
    Product product;

    printf("Enter the product name: ");
    scanf("%s", product.name);

    printf("Enter the product quantity: ");
    scanf("%d", &product.quantity);

    printf("Enter the product price: ");
    scanf("%f", &product.price);

    // Add the product to the inventory
    inventory[sizeof(inventory) / sizeof(Product)] = product;
}

void removeProduct() {
    char name[50];

    printf("Enter the name of the product to remove: ");
    scanf("%s", name);

    // Find the product in the inventory
    int index = -1;
    for (int i = 0; i < sizeof(inventory) / sizeof(Product); i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Remove the product from the inventory
    if (index != -1) {
        for (int i = index; i < sizeof(inventory) / sizeof(Product) - 1; i++) {
            inventory[i] = inventory[i + 1];
        }
    } else {
        printf("Product not found.\n");
    }
}

void updateProduct() {
    char name[50];
    int choice;
    float value;

    printf("Enter the name of the product to update: ");
    scanf("%s", name);

    // Find the product in the inventory
    int index = -1;
    for (int i = 0; i < sizeof(inventory) / sizeof(Product); i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Update the product
    if (index != -1) {
        do {
            printf("1. Update quantity\n");
            printf("2. Update price\n");
            printf("3. Quit\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    printf("Enter the new quantity: ");
                    scanf("%d", &value);
                    inventory[index].quantity = value;
                    break;
                case 2:
                    printf("Enter the new price: ");
                    scanf("%f", &value);
                    inventory[index].price = value;
                    break;
                case 3:
                    break;
                default:
                    printf("Invalid choice. Please try again.\n");
            }
        } while (choice != 3);
    } else {
        printf("Product not found.\n");
    }
}

void displayProducts() {
    printf("Product Inventory:\n");
    printf("--------------------\n");
    printf("Name\tQuantity\tPrice\n");
    for (int i = 0; i < sizeof(inventory) / sizeof(Product); i++) {
        printf("%s\t%d\t%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}