//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void addProduct(char* name, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strncpy(products[num_products].name, name, MAX_NAME_LENGTH);
    products[num_products].quantity = quantity;
    num_products++;
}

void removeProduct(char* name) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            int j;
            for (j = i; j < num_products - 1; j++) {
                strcpy(products[j].name, products[j+1].name);
                products[j].quantity = products[j+1].quantity;
            }
            num_products--;
            return;
        }
    }
    printf("Error: Product not found.\n");
}

void displayInventory() {
    printf("Inventory:\n");
    printf("-----------------\n");
    printf("Product Name | Quantity\n");
    printf("-----------------\n");
    int i;
    for (i = 0; i < num_products; i++) {
        printf("%s | %d\n", products[i].name, products[i].quantity);
    }
    printf("-----------------\n");
}

int main() {
    int choice;
    while (1) {
        printf("Product Inventory System\n");
        printf("1. Add Product\n");
        printf("2. Remove Product\n");
        printf("3. Display Inventory\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[MAX_NAME_LENGTH];
                int quantity;
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter product quantity: ");
                scanf("%d", &quantity);
                addProduct(name, quantity);
                break;
            case 2:
                char name2[MAX_NAME_LENGTH];
                printf("Enter product name to remove: ");
                scanf("%s", name2);
                removeProduct(name2);
                break;
            case 3:
                displayInventory();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}