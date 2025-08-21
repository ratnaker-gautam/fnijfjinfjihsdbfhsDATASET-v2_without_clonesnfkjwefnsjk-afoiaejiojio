//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 50

typedef struct {
    char name[50];
    int stock;
    float price;
} Product;

void initProducts(Product products[], int size) {
    for (int i = 0; i < size; ++i) {
        strcpy(products[i].name, "");
        products[i].stock = 0;
        products[i].price = 0.0;
    }
}

int addProduct(Product products[], char name[], int stock, float price, int *count) {
    for (int i = 0; i < *count; ++i) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].stock += stock;
            return 1;
        }
    }

    if (*count == MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return 0;
    }

    strcpy(products[*count].name, name);
    products[*count].stock = stock;
    products[*count].price = price;
    (*count)++;

    return 1;
}

int removeProduct(Product products[], char name[], int *count) {
    for (int i = 0; i < *count; ++i) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < *count - 1; ++j) {
                strcpy(products[j].name, products[j + 1].name);
            }
            (*count)--;
            return 1;
        }
    }

    printf("Product not found.\n");
    return 0;
}

void displayProducts(Product products[], int count) {
    for (int i = 0; i < count; ++i) {
        printf("%s: %d units, $%.2f per unit\n", products[i].name, products[i].stock, products[i].price);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int count = 0;

    initProducts(products, MAX_PRODUCTS);

    char name[50];
    int stock, choice;
    float price;

    while (1) {
        printf("\nProduct Inventory System\n");
        printf("1. Add Product\n");
        printf("2. Remove Product\n");
        printf("3. Display Products\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter product name: ");
                scanf("%s", name);
                printf("Enter stock: ");
                scanf("%d", &stock);
                printf("Enter price: ");
                scanf("%f", &price);
                addProduct(products, name, stock, price, &count);
                break;

            case 2:
                printf("Enter product name: ");
                scanf("%s", name);
                removeProduct(products, name, &count);
                break;

            case 3:
                displayProducts(products, count);
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}