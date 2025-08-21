//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_QUANTITY 1000
#define MAX_PRICE 100000

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    int quantity;
    double price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product() {
    num_products++;
}

void remove_product(int index) {
    num_products--;
}

void display_products() {
    printf("Product Inventory:\n");
    printf("--------------------\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - %s (%d in stock) - $%.2f\n", i+1, products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

void search_product(char *name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(name, products[i].name) == 0) {
            printf("Product found: %s\n", products[i].name);
            printf("Description: %s\n", products[i].description);
            printf("Quantity in stock: %d\n", products[i].quantity);
            printf("Price: $%.2f\n", products[i].price);
            return;
        }
    }
    printf("Product not found.\n");
}

int main() {
    char choice;
    do {
        printf("Product Inventory System\n");
        printf("------------------------\n");
        printf("1. Add product\n");
        printf("2. Remove product\n");
        printf("3. Display products\n");
        printf("4. Search for a product\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                add_product();
                break;
            case '2':
                remove_product(0);
                break;
            case '3':
                display_products();
                break;
            case '4':
                char name[MAX_NAME_LEN];
                printf("Enter product name to search: ");
                scanf("%s", name);
                search_product(name);
                break;
            case '5':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= '5');

    return 0;
}