//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CATEGORIES 10
#define MAX_ORDERS 50

typedef struct {
    char name[50];
    int quantity;
    float price;
    int category;
} Product;

typedef struct {
    char name[20];
    int code;
} Category;

typedef struct {
    int order_id;
    char customer_name[50];
    float total_price;
    int num_products;
    Product products[MAX_PRODUCTS];
} Order;

int main() {
    FILE *fptr;
    fptr = fopen("products.txt", "rb");
    if (fptr == NULL) {
        printf("File does not exist.\n");
        exit(1);
    }

    Product products[MAX_PRODUCTS];
    int num_products = 0;

    while (fread(&products[num_products], sizeof(Product), 1, fptr) == 1) {
        num_products++;
    }

    fclose(fptr);

    printf("Total number of products: %d\n", num_products);

    for (int i = 0; i < num_products; i++) {
        printf("Product %d:\n", i + 1);
        printf("Name: %s\n", products[i].name);
        printf("Quantity: %d\n", products[i].quantity);
        printf("Price: $%.2f\n\n", products[i].price);
    }

    return 0;
}