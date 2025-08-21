//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_SIZE 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_SIZE];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void addProduct(char* name, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum product limit reached.\n");
        return;
    }
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    num_products++;
}

void removeProduct(char* name) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            num_products--;
            break;
        }
    }
}

void updateProductQuantity(char* name, int quantity) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            break;
        }
    }
}

void displayProducts() {
    int i;
    printf("Product Inventory:\n");
    for (i = 0; i < num_products; i++) {
        printf("%s - %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    int choice = 0;
    while (choice!= 4) {
        printf("1. Add product\n2. Remove product\n3. Update product quantity\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char name[MAX_NAME_SIZE];
                int quantity;
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter product quantity: ");
                scanf("%d", &quantity);
                addProduct(name, quantity);
                break;
            case 2:
                char remove_name[MAX_NAME_SIZE];
                printf("Enter product name to remove: ");
                scanf("%s", remove_name);
                removeProduct(remove_name);
                break;
            case 3:
                char update_name[MAX_NAME_SIZE];
                int update_quantity;
                printf("Enter product name to update: ");
                scanf("%s", update_name);
                printf("Enter new product quantity: ");
                scanf("%d", &update_quantity);
                updateProductQuantity(update_name, update_quantity);
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
        displayProducts();
    }
    return 0;
}