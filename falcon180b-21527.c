//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct {
    char name[100];
    int quantity;
    float price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name, int quantity, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;

    num_products++;
}

void remove_product(int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: Invalid product index.\n");
        return;
    }

    num_products--;
    memmove(&products[index], &products[index + 1], sizeof(Product) * (num_products - index));
}

void display_products() {
    printf("Product Name | Quantity | Price\n");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < num_products; i++) {
        printf("%-20s | %d | $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    char choice;

    do {
        printf("Product Inventory System\n");
        printf("-------------------------\n");
        printf("1. Add product\n");
        printf("2. Remove product\n");
        printf("3. Display products\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            char name[100];
            int quantity;
            float price;
            printf("Enter product name: ");
            scanf("%s", name);
            printf("Enter product quantity: ");
            scanf("%d", &quantity);
            printf("Enter product price: $");
            scanf("%f", &price);
            add_product(name, quantity, price);
            break;

        case '2':
            int index;
            printf("Enter product index to remove: ");
            scanf("%d", &index);
            remove_product(index);
            break;

        case '3':
            display_products();
            break;

        case '4':
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= '4');

    return 0;
}