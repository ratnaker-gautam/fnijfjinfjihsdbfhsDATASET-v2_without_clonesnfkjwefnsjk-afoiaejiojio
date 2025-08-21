//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCT_NAME_LENGTH 100
#define MAX_PRODUCT_DESCRIPTION_LENGTH 500
#define MAX_PRODUCTS 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    char description[MAX_PRODUCT_DESCRIPTION_LENGTH];
    int quantity;
    double price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void initialize_product_database() {
    num_products = 0;
}

int add_product(char *name, char *description, int quantity, double price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: product database is full.\n");
        return -1;
    }

    int index = num_products;
    num_products++;

    strcpy(products[index].name, name);
    strcpy(products[index].description, description);
    products[index].quantity = quantity;
    products[index].price = price;

    return index;
}

void print_product_list() {
    printf("Product List:\n");
    printf("------------------------------\n");
    printf("ID\tName\tDescription\tQuantity\tPrice\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d\t%s\t%s\t%d\t$%.2f\n", i, products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

int main() {
    initialize_product_database();

    int choice;
    while (1) {
        printf("Product Inventory System\n");
        printf("------------------------------\n");
        printf("1. Add product\n");
        printf("2. Print product list\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_PRODUCT_NAME_LENGTH];
            char description[MAX_PRODUCT_DESCRIPTION_LENGTH];
            int quantity;
            double price;

            printf("Enter product name: ");
            scanf("%s", name);
            printf("Enter product description: ");
            scanf("%s", description);
            printf("Enter product quantity: ");
            scanf("%d", &quantity);
            printf("Enter product price: $");
            scanf("%lf", &price);

            int index = add_product(name, description, quantity, price);
            if (index >= 0) {
                printf("Product added successfully with ID %d.\n", index);
            }
            break;

        case 2:
            print_product_list();
            break;

        case 3:
            printf("Thank you for using the Product Inventory System!\n");
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}