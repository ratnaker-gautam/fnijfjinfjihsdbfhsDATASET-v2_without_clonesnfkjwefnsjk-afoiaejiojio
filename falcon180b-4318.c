//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

struct product {
    char name[MAX_NAME_LENGTH];
    int quantity;
};

void initialize_products(struct product products[]) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        products[i].quantity = 0;
        strcpy(products[i].name, "");
    }
}

void add_product(struct product products[], char name[], int quantity) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, "") == 0) {
            strcpy(products[i].name, name);
            products[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Maximum number of products reached.\n");
}

void remove_product(struct product products[], char name[]) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = 0;
            strcpy(products[i].name, "");
            return;
        }
    }
    printf("Error: Product not found.\n");
}

void update_product_quantity(struct product products[], char name[], int quantity) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Product not found.\n");
}

void display_products(struct product products[]) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, "")!= 0) {
            printf("%s: %d\n", products[i].name, products[i].quantity);
        }
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    initialize_products(products);
    int choice;
    char name[MAX_NAME_LENGTH];
    int quantity;
    do {
        printf("Product Inventory System\n");
        printf("1. Add product\n");
        printf("2. Remove product\n");
        printf("3. Update product quantity\n");
        printf("4. Display products\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Enter product name: ");
            scanf("%s", name);
            printf("Enter product quantity: ");
            scanf("%d", &quantity);
            add_product(products, name, quantity);
            break;
        case 2:
            printf("Enter product name: ");
            scanf("%s", name);
            remove_product(products, name);
            break;
        case 3:
            printf("Enter product name: ");
            scanf("%s", name);
            printf("Enter new product quantity: ");
            scanf("%d", &quantity);
            update_product_quantity(products, name, quantity);
            break;
        case 4:
            display_products(products);
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 5);
    return 0;
}